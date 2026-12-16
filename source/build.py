"""Build a Win64 PE from a freestanding C translation unit using GNU binutils.
No third-party runtime, SDK, or import libraries are required.
Run on x86_64 Linux with gcc, objcopy, and a PE-enabled GNU linker.
"""
import pathlib, re, struct, subprocess, sys

ROOT=pathlib.Path(__file__).resolve().parent
def run(*args):
    subprocess.run(args,cwd=ROOT,check=True)
def u16(data,off): return struct.unpack_from("<H",data,off)[0]
def u32(data,off): return struct.unpack_from("<I",data,off)[0]
def put16(data,off,n): struct.pack_into("<H",data,off,n)
def put32(data,off,n): struct.pack_into("<I",data,off,n)
def put64(data,off,n): struct.pack_into("<Q",data,off,n)
def cstr(data,off): return bytes(data[off:]).split(b"\0",1)[0].decode("ascii")

def patch_coff(elf_path,coff_path):
    """objcopy translates symbols but not ELF PC-relative relocation types.
    Rewrite COFF relocation types/addends according to ELF64 RELA semantics."""
    elf=elf_path.read_bytes(); coff=bytearray(coff_path.read_bytes())
    assert elf[:6]==b"\x7fELF\x02\x01"
    shoff=struct.unpack_from("<Q",elf,40)[0]
    shentsize,shnum,shstr=struct.unpack_from("<HHH",elf,58)
    sections=[struct.unpack_from("<IIQQQQIIQQ",elf,shoff+i*shentsize) for i in range(shnum)]
    names=sections[shstr][4]
    section_names=[cstr(elf,names+s[0]) for s in sections]
    nsec=u16(coff,2); symoff=u32(coff,8); nsyms=u32(coff,12)
    string_table=symoff+nsyms*18
    coff_sections={}
    for i in range(nsec):
        off=20+i*40
        raw=bytes(coff[off:off+8]).split(b"\0",1)[0].decode()
        name=cstr(coff,string_table+int(raw[1:])) if raw.startswith("/") else raw
        coff_sections[name]=(u32(coff,off+20),u32(coff,off+24),u16(coff,off+32),i+1)
    # COFF symbol indices also differ because the conversion inserts auxiliary
    # symbols. Match the ELF target section and value explicitly.
    coff_by_section={}
    i=0
    while i<nsyms:
        pos=symoff+i*18
        name=cstr(coff,string_table+u32(coff,pos+4)) if u32(coff,pos)==0 else bytes(coff[pos:pos+8]).split(b"\0",1)[0].decode("ascii")
        val=u32(coff,pos+8)
        section=struct.unpack_from("<h",coff,pos+12)[0]
        coff_by_section.setdefault(section,[]).append((i,val,name))
        i+=1+coff[pos+17]
    count=0
    for sec in sections:
        if sec[1]!=4: continue
        name=section_names[sec[7]]
        base,relbase,nrel,_=coff_sections[name]
        symtab=sections[sec[6]]
        relocs={u32(coff,relbase+i*10):relbase+i*10 for i in range(nrel)}
        for pos in range(sec[4],sec[4]+sec[5],sec[9]):
            address,info,addend=struct.unpack_from("<QQq",elf,pos)
            typ=info&0xffffffff
            sympos=symtab[4]+(info>>32)*symtab[9]
            _,_,_,target,elfval,_=struct.unpack_from("<IBBHQQ",elf,sympos)
            target_name=section_names[target]
            target_section=coff_sections[target_name][3]
            candidates=coff_by_section[target_section]
            index,coffval,_=min(candidates,key=lambda item:abs(item[1]-elfval))
            put32(coff,relocs[address]+4,index)
            addend+=elfval-coffval
            if typ in (2,4): # R_X86_64_PC32 / PLT32
                ct=4; struct.pack_into("<i",coff,base+address,addend+4)
            elif typ==1: # R_X86_64_64
                ct=1; struct.pack_into("<q",coff,base+address,addend)
            elif typ in (10,11): # R_X86_64_32 / 32S
                ct=2; struct.pack_into("<i",coff,base+address,addend)
            else: raise RuntimeError(f"Unhandled relocation {typ} in {name}")
            put16(coff,relocs[address]+8,ct); count+=1
    coff_path.write_bytes(coff); print("Rewrote",count,"COFF relocations")

def patch_imports(exe):
    data=bytearray(exe.read_bytes()); pe=u32(data,0x3c)
    assert data[pe:pe+4]==b"PE\0\0"
    nsec=u16(data,pe+6); opt=pe+24; assert u16(data,opt)==0x20b
    sh=opt+u16(data,pe+20); sections={}
    for i in range(nsec):
        off=sh+i*40; name=bytes(data[off:off+8]).split(b"\0",1)[0].decode()
        sections[name]=(u32(data,off+12),u32(data,off+20),u32(data,off+16))
    irva,ioff,ilen=sections[".imptab"]; trva,toff,tlen=sections[".winimp"]
    groups=[]; active=[]
    for line in (ROOT/"imports.inc").read_text().splitlines():
        m=re.match(r"API\((\w+),\s*[^,]+,\s*(\w+),",line)
        if m:
            dll,name=m.groups()
            active.append((dll,name))
        m=re.match(r"END\((\w+)\)",line)
        if m:
            assert active and all(x[0]==m.group(1) for x in active)
            groups.append((m.group(1)+".dll",[x[1] for x in active])); active=[]
    assert not active
    buf=bytearray(ilen); iat=bytearray(tlen)
    cursor=(len(groups)+1)*20
    def reserve(n,align=1):
        nonlocal cursor
        cursor=(cursor+align-1)&~(align-1)
        result=cursor; cursor+=n
        assert cursor<=len(buf)
        return result
    def add(b,align=1):
        p=reserve(len(b),align);buf[p:p+len(b)]=b;return p
    slot=0
    for i,(dll,functions) in enumerate(groups):
        dllpos=add(dll.encode()+b"\0"); lookup=reserve(8*(len(functions)+1),8)
        first=slot
        for j,fn in enumerate(functions):
            name=add(b"\0\0"+fn.encode()+b"\0",2)
            put64(buf,lookup+j*8,irva+name);put64(iat,slot,irva+name);slot+=8
        slot+=8
        struct.pack_into("<IIIII",buf,i*20,irva+lookup,0,0,irva+dllpos,trva+first)
    assert slot<=tlen
    data[ioff:ioff+ilen]=buf; data[toff:toff+tlen]=iat
    directory=opt+112
    put32(data,directory+8,irva); put32(data,directory+12,(len(groups)+1)*20)
    put32(data,directory+12*8,trva);put32(data,directory+12*8+4,slot)
    # Recompute the PE checksum now that its import directories are populated.
    checksum_offset=opt+64
    put32(data,checksum_offset,0)
    checksum=0
    for i in range(0,len(data),2):
        word=data[i]+((data[i+1]<<8) if i+1<len(data) else 0)
        checksum=(checksum+word)
        checksum=(checksum&0xffff)+(checksum>>16)
    checksum=(checksum&0xffff)+(checksum>>16)
    put32(data,checksum_offset,(checksum+len(data))&0xffffffff)
    exe.write_bytes(data)
    print("Patched",len(groups),"import DLLs,",slot//8-len(groups),"functions")

def main():
    run("gcc","-std=c11","-O2","-ffreestanding","-fno-builtin","-fshort-wchar",
        "-fno-stack-protector","-fno-asynchronous-unwind-tables","-fno-unwind-tables",
        "-mno-red-zone","-maccumulate-outgoing-args","-fPIE","-fno-ident","-Wall","-Wextra",
        "-c","pulsepc.c","-o","pulsepc.elf.o")
    run("objcopy","-O","pe-x86-64","pulsepc.elf.o","pulsepc.obj")
    patch_coff(ROOT/"pulsepc.elf.o",ROOT/"pulsepc.obj")
    out=ROOT.parent/"PulsePC.exe"
    run("ld","-mi386pep","--subsystem","windows","--entry","entry","--image-base","0x140000000",
        "--nxcompat","--dynamicbase","--enable-reloc-section","--disable-auto-import",
        "-Map","link.map","-o",str(out),"pulsepc.obj")
    patch_imports(out)
    print("Built",out)
if __name__=="__main__":main()
