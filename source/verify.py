"""Inspect linked executable, verify each machine-code relocation, imports and ASLR."""
from pathlib import Path
import re,struct
from build import u16,u32,cstr

ROOT=Path(__file__).resolve().parent
elf=(ROOT/"pulsepc.elf.o").read_bytes()
exe=(ROOT.parent/"PulsePC.exe").read_bytes()
pe=u32(exe,0x3c);assert exe[pe:pe+4]==b"PE\0\0"
assert u16(exe,pe+4)==0x8664
opt=pe+24; assert u16(exe,opt)==0x20b and u16(exe,opt+68)==2
assert u16(exe,opt+70)&0x140==0x140
imagebase=struct.unpack_from("<Q",exe,opt+24)[0]
sh=opt+u16(exe,pe+20)
sections=[]
for i in range(u16(exe,pe+6)):
    off=sh+i*40
    name=exe[off:off+8].split(b"\0")[0].decode()
    vsize,rva,rawsize,raw=struct.unpack_from("<IIII",exe,off+8)
    flags=u32(exe,off+36)
    assert rva%4096==0 and rva<u32(exe,opt+56)
    assert not(rawsize and raw+rawsize>len(exe))
    sections.append(dict(name=name,rva=rva,raw=raw,rawsize=rawsize,vsize=vsize,flags=flags))
def offset(rva):
    for sec in sections:
        if sec["rva"]<=rva<sec["rva"]+sec["rawsize"]:
            return sec["raw"]+rva-sec["rva"]
    raise ValueError(hex(rva))
entry=u32(exe,opt+16)
assert any(s["rva"]<=entry<s["rva"]+s["vsize"] and s["flags"]&0x20000000 for s in sections)
assert u32(exe,opt+112+5*8)!=0,"Missing base relocation directory"
mapping={m.group(1):int(m.group(2),16) for m in re.finditer(r"^\s+(\.[^\s]+)\s+(0x[0-9a-f]+)\s+0x[0-9a-f]+ pulsepc\.obj$", (ROOT/"link.map").read_text(),re.M)}
shoff=struct.unpack_from("<Q",elf,40)[0]; shentsize,shnum,shstr=struct.unpack_from("<HHH",elf,58)
esh=[struct.unpack_from("<IIQQQQIIQQ",elf,shoff+i*shentsize) for i in range(shnum)]
enames=[cstr(elf,esh[shstr][4]+s[0]) for s in esh]
verified=0
for sec in esh:
    if sec[1]!=4:continue
    place=mapping[enames[sec[7]]]
    syms=esh[sec[6]]
    for pos in range(sec[4],sec[4]+sec[5],sec[9]):
        address,info,addend=struct.unpack_from("<QQq",elf,pos)
        _,_,_,target,val,_=struct.unpack_from("<IBBHQQ",elf,syms[4]+(info>>32)*syms[9])
        S=mapping[enames[target]]+val
        P=place+address
        typ=info&0xffffffff
        o=offset(P-imagebase)
        if typ in (2,4):
            actual=struct.unpack_from("<i",exe,o)[0];expect=S+addend-P
        elif typ==1:
            actual=struct.unpack_from("<Q",exe,o)[0];expect=S+addend
        elif typ in (10,11):
            actual=u32(exe,o);expect=(S+addend)&0xffffffff
        else:raise AssertionError(typ)
        assert expect==actual,(enames[sec[7]],hex(address),hex(typ),hex(expect),hex(actual))
        verified+=1
expected=[]
for line in (ROOT/"imports.inc").read_text().splitlines():
    m=re.match(r"API\((\w+),\s*[^,]+,\s*(\w+),",line)
    if m: expected.append((m.group(1)+".dll",m.group(2)))
found=[]
imp=offset(u32(exe,opt+112+8))
while any(exe[imp:imp+20]):
    lookup,_,_,dll,iat=struct.unpack_from("<IIIII",exe,imp)
    name=cstr(exe,offset(dll))
    th=offset(lookup);ip=offset(iat)
    i=0
    while (v:=struct.unpack_from("<Q",exe,th+8*i)[0]):
        assert v==struct.unpack_from("<Q",exe,ip+8*i)[0]
        found.append((name,cstr(exe,offset(v)+2)));i+=1
    assert struct.unpack_from("<Q",exe,ip+8*i)[0]==0
    imp+=20
assert found==expected
print(f"Verified native x64 Windows GUI PE: {verified} linked relocations, {len(found)} import functions, valid entry point and base-relocation directory.")
