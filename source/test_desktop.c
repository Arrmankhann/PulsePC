/* Executes the actual PE code in a Linux test harness with mocked Windows APIs.
   Does not replace an end-to-end Windows desktop test. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <setjmp.h>
#include <assert.h>
#include "pulsepc.c"
static WNDPROC callback;
static U64 tick=400000;
static int syscalls,entrycalls,sequence,draws,reportWrites,exitStatus=-1;
static int sawCPU,sawHardware,sawDiagnostics,sawProcesses,sawReport,sawProcess,sawSensors,sawStorage,sawDrivers,sawServices,sawAdvice,stops,starts,depends,protectedOpen,spoolerRunning=1;
static U32 pipePos;
static const char mockInventory[]="T|54|CPU Package\r\nZ|43\r\nTHERMALDONE\r\nD|Test SSD|Healthy|SSD|512000000000|34|7|1200|0|0\r\nD|Test HDD|Healthy|HDD|1000000000000|||||\r\nS|2|0\r\nR|Test Display Adapter|DISPLAY|31.0.15.5555|2026-10-10\r\nINVENTORYDONE\r\n";
static jmp_buf done;
static const PTR fakeWindow=(PTR)123;
static UPTR WIN generic(void){return 1;}
static void WIN fakeExit(U32 code){exitStatus=(int)code;longjmp(done,1);}
static U16 WIN fakeRegister(const WNDCLASSEXW *w){assert(w->size==80&&w->proc);callback=w->proc;return 1;}
static PTR WIN fakeCreate(U32 ex,const W*cls,const W*label,U32 style,int x,int y,int width,int height,PTR parent,PTR menu,PTR inst,PTR param){
 (void)ex;(void)label;(void)style;(void)x;(void)y;(void)width;(void)height;(void)parent;(void)menu;(void)inst;(void)param;
 if(contains(cls,L"PulsePCNativeWindow")){entrycalls++;assert(callback);callback(fakeWindow,WM_CREATE,0,0);callback(fakeWindow,WM_SIZE,0,0);return fakeWindow;}
 return (PTR)(UPTR)(1000+entrycalls++);
}
static BOOL WIN fakeRect(PTR hwnd,RECT *r){(void)hwnd;*r=(RECT){0,0,1100,740};return 1;}
static BOOL WIN fakeTimes(FILETIME*i,FILETIME*k,FILETIME*u){
 U32 n=(U32)++syscalls;*i=(FILETIME){1000*n,0};*k=(FILETIME){3000*n,0};*u=(FILETIME){2000*n,0};return 1;
}
static BOOL WIN fakeMemory(MEMORYSTATUSEX*m){assert(m->length==64);m->total=16ULL<<30;m->available=10ULL<<30;m->load=38;return 1;}
static void WIN fakeSystem(SYSTEM_INFO*s){s->processors=12;}
static U32 WIN fakeWindows(W*b,U32 n){copy(b,n,L"C:\\Windows");return 10;}
static U32 WIN fakeDrives(U32 n,W*b){assert(n>=9);const W src[]=L"C:\\\0D:\\\0";memcpy(b,src,sizeof(src));return 8;}
static U32 WIN fakeDriveType(const W*p){(void)p;return 3;}
static BOOL WIN fakeSpace(const W *p,U64 *avail,U64 *total,U64 *free){*total=512ULL<<30;*avail=(p[0]==L'C'?128ULL:256ULL)<<30;*free=*avail;return 1;}
static U64 WIN fakeTick(void){return tick;}
static U32 WIN fakeInterfaces(void *buffer,U32 *size,BOOL order){(void)order;assert(*size>=sizeof(MIB_IFTABLE));MIB_IFTABLE*t=buffer;t->count=1;t->rows[0].index=7;t->rows[0].type=6;t->rows[0].oper=5;t->rows[0].inOctets=(U32)tick*4;t->rows[0].outOctets=(U32)tick*2;return 0;}
static BOOL WIN fakeFirst(PTR handle,PROCESSENTRY32W*p){(void)handle;assert(p->size==568);p->pid=42;copy(p->name,260,L"ExampleGame.exe");return 1;}
static BOOL WIN fakeNext(PTR handle,PROCESSENTRY32W*p){(void)handle;(void)p;return 0;}
static PTR WIN fakeOpen(U32 access,BOOL inherit,U32 pid){(void)access;(void)inherit;return (PTR)(UPTR)pid;}
static BOOL WIN fakeProcessMem(PTR h,PROCESS_MEMORY_COUNTERS*m,U32 n){(void)h;assert(n==sizeof(*m));m->working=512ULL<<20;return 1;}
static BOOL WIN fakeProcessTimes(PTR h,FILETIME*c,FILETIME*x,FILETIME*k,FILETIME*u){(void)h;*c=(FILETIME){1,0};*x=(FILETIME){0,0};*k=(FILETIME){(U32)(tick*1000),0};*u=(FILETIME){(U32)(tick*1000),0};return 1;}
static BOOL WIN fakeGPU(const W *name,U32 i,DISPLAY_DEVICEW*d,U32 flags){(void)name;(void)flags;if(i)return 0;copy(d->description,128,L"Test Display Adapter");return 1;}
static I32 WIN fakeRegistry(PTR h,const W*key,const W*val,U32 flags,U32*type,void*out,U32*n){(void)h;(void)key;(void)flags;(void)type;
 const W*value=contains(val,L"ProcessorName")?L"Test 12-core processor":contains(val,L"CurrentBuild")?L"26100":contains(val,L"SystemProduct")?L"Test PC":L"Windows";
 copy(out,*n/2,value);return 0;}
static void WIN fakeClock(SYSTEMTIME*t){*t=(SYSTEMTIME){2026,12,3,16,12,34,56,0};}
static PTR WIN fakeBeginPaint(PTR hwnd,PAINTSTRUCT*p){(void)hwnd;p->dc=(PTR)1;return p->dc;}
static int WIN fakeDraw(PTR dc,const W*s,int len,RECT*r,U32 flags){(void)dc;(void)len;(void)r;(void)flags;draws++;
 if(contains(s,L"CPU utilization"))sawCPU=1;
 if(contains(s,L"Test Display Adapter"))sawHardware=1;
 if(contains(s,L"Snapshot: 2026-12-16"))sawDiagnostics=1;
 if(contains(s,L"Working set"))sawProcesses=1;
 if(contains(s,L"ExampleGame.exe"))sawProcess=1;
 if(contains(s,L"NVIDIA Test GPU"))sawSensors=1;
 if(contains(s,L"Test SSD"))sawStorage=1;
 if(contains(s,L"31.0.15.5555"))sawDrivers=1;
 if(contains(s,L"Print Spooler"))sawServices=1;
 if(contains(s,L"Troubleshooting recommendations"))sawAdvice=1;
 return 1;}
static U32 WIN fakeSystemDirectory(W*b,U32 n){copy(b,n,L"C:\\Windows\\System32");return 19;}
static PTR WIN fakeLoad(const W*p,PTR f,U32 flags){(void)f;(void)flags;assert(contains(p,L"nvml.dll"));return (PTR)321;}
static int WIN nvInitMock(void){return 0;}
static int WIN nvCountMock(U32*n){*n=1;return 0;}
static int WIN nvGetMock(U32 i,PTR*p){assert(i==0);*p=(PTR)322;return 0;}
static int WIN nvNameMock(PTR p,char*b,U32 n){(void)p;const char*s="NVIDIA Test GPU";assert(n>16);memcpy(b,s,16);return 0;}
static int WIN nvTempMock(PTR p,U32 kind,U32*t){(void)p;assert(kind==0);*t=65;return 0;}
static int WIN nvUseMock(PTR p,NVUtil*u){(void)p;u->gpu=47;u->memory=25;return 0;}
static int WIN nvMemMock(PTR p,NVMem*m){(void)p;m->total=12ULL<<30;m->used=4ULL<<30;m->free=m->total-m->used;return 0;}
static int WIN nvVersionMock(char*b,U32 n){assert(n>8);memcpy(b,"555.55",7);return 0;}
static PTR WIN fakeProcAddress(PTR h,const char*n){(void)h;
 if(!strcmp(n,"nvmlInit_v2")||!strcmp(n,"nvmlShutdown"))return (PTR)nvInitMock;
 if(!strcmp(n,"nvmlDeviceGetCount_v2"))return (PTR)nvCountMock;
 if(!strcmp(n,"nvmlDeviceGetHandleByIndex_v2"))return (PTR)nvGetMock;
 if(!strcmp(n,"nvmlDeviceGetName"))return (PTR)nvNameMock;
 if(!strcmp(n,"nvmlDeviceGetTemperature"))return (PTR)nvTempMock;
 if(!strcmp(n,"nvmlDeviceGetUtilizationRates"))return (PTR)nvUseMock;
 if(!strcmp(n,"nvmlDeviceGetMemoryInfo"))return (PTR)nvMemMock;
 if(!strcmp(n,"nvmlSystemGetDriverVersion"))return (PTR)nvVersionMock;
 return 0;
}
static int WIN fakeMulti(U32 cp,U32 flags,const char*s,int n,W*b,int cap){(void)cp;(void)flags;int i=0;if(n<0)n=(int)strlen(s)+1;while(i<n&&i<cap){b[i]=(unsigned char)s[i];i++;}return i;}
static BOOL WIN fakePipe(PTR*r,PTR*w,SECURITY_ATTRIBUTES*a,U32 size){(void)a;(void)size;*r=(PTR)1010;*w=(PTR)1011;return 1;}
static BOOL WIN fakeCreateProcess(const W*exe,W*cmd,SECURITY_ATTRIBUTES*a,SECURITY_ATTRIBUTES*b,BOOL inherit,U32 flags,PTR env,const W*dir,STARTUPINFOW*si,PROCESS_INFORMATION*pi){
 (void)a;(void)b;(void)flags;(void)env;(void)dir;assert(inherit&&si->cb==104&&contains(exe,L"powershell.exe")&&contains(cmd,L"Get-PhysicalDisk"));
 pipePos=0;pi->process=(PTR)1012;pi->thread=(PTR)1013;return 1;
}
static BOOL WIN fakePeek(PTR p,void*b,U32 n,U32*read,U32*avail,U32*left){(void)p;(void)b;(void)n;(void)read;(void)left;*avail=(U32)strlen(mockInventory)-pipePos;return 1;}
static BOOL WIN fakeRead(PTR p,void*b,U32 n,U32*read,PTR over){(void)p;(void)over;U32 rem=(U32)strlen(mockInventory)-pipePos;*read=n<rem?n:rem;memcpy(b,mockInventory+pipePos,*read);pipePos+=*read;return 1;}
static U32 WIN fakeWait(PTR p,U32 t){(void)p;(void)t;return pipePos==strlen(mockInventory)?0:258;}
static BOOL WIN fakeExitCode(PTR p,U32*c){(void)p;*c=0;return 1;}
static PTR WIN fakeOpenSC(const W*a,const W*b,U32 rights){(void)a;(void)b;(void)rights;return (PTR)2100;}
static BOOL WIN fakeEnumSvc(PTR mgr,U32 a,U32 b,U32 c,void*out,U32 cap,U32*need,U32*count,U32*resume,const W*g){
 (void)mgr;(void)a;(void)b;(void)c;(void)g;assert(cap>=2*sizeof(ENUM_SERVICE_STATUS_PROCESSW));ENUM_SERVICE_STATUS_PROCESSW*r=out;memset(r,0,2*sizeof(*r));
 r[0].name=(W*)L"Spooler";r[0].display=(W*)L"Print Spooler";r[0].status.state=spoolerRunning?4:1;r[0].status.controls=spoolerRunning?1:0;
 r[1].name=(W*)L"WinDefend";r[1].display=(W*)L"Microsoft Defender Antivirus Service";r[1].status.state=4;r[1].status.controls=1;
 *need=0;*count=2;*resume=0;return 1;
}
static PTR WIN fakeOpenSvc(PTR mgr,const W*n,U32 rights){(void)mgr;(void)rights;if(same(n,L"WinDefend"))protectedOpen++;assert(same(n,L"Spooler"));return (PTR)2101;}
static BOOL WIN fakeQuerySvc(PTR h,U32 level,void*out,U32 n,U32*need){(void)h;(void)level;assert(n>=sizeof(SERVICE_STATUS_PROCESS));SERVICE_STATUS_PROCESS*s=out;memset(s,0,sizeof(*s));s->state=spoolerRunning?4:1;s->controls=spoolerRunning?1:0;*need=sizeof(*s);return 1;}
static BOOL WIN fakeDepend(PTR h,U32 state,void*out,U32 maxv,U32*need,U32*count){(void)h;(void)state;(void)out;(void)maxv;*need=depends?100:0;*count=0;return !depends;}
static BOOL WIN fakeControl(PTR h,U32 cmd,SERVICE_STATUS*s){(void)h;assert(cmd==1&&!depends&&spoolerRunning);stops++;spoolerRunning=0;s->state=1;return 1;}
static BOOL WIN fakeStartSvc(PTR h,U32 n,const W**a){(void)h;(void)n;(void)a;assert(!spoolerRunning);starts++;spoolerRunning=1;return 1;}
static int WIN fakeBox(PTR h,const W*msg,const W*t,U32 flags){(void)h;(void)msg;(void)t;return (flags&0xf)==4?6:1;}
static BOOL WIN fakeSave(OPENFILENAMEW*o){assert(o->size==152);copy(o->file,o->maxFile,L"C:\\Test.pdf");o->filterIndex=1;return 1;}
static BOOL WIN fakeWrite(PTR f,const void *buffer,U32 size,U32 *w,PTR o){(void)f;(void)o;*w=size;reportWrites++;assert(size>1000&&!memcmp(buffer,"%PDF-1.4",8));FILE*pdfOut=fopen("test_output.pdf","wb");assert(pdfOut);assert(fwrite(buffer,1,size,pdfOut)==size);fclose(pdfOut);sawReport=1;return 1;}
static BOOL WIN fakeMessage(MSG*m,PTR hwnd,U32 minv,U32 maxv){(void)hwnd;(void)minv;(void)maxv;memset(m,0,sizeof(*m));m->hwnd=fakeWindow;
 static const struct {U32 msg;UPTR wp;IPTR lp;int dep;} events[]={
 {WM_PAINT,0,0,0},{WM_TIMER,1,0,0},{WM_PAINT,0,0,0},{WM_COMMAND,101,0,0},{WM_PAINT,0,0,0},
 {WM_COMMAND,102,0,0},{WM_PAINT,0,0,0},{WM_COMMAND,131,0,0},{WM_PAINT,0,0,0},
 {WM_COMMAND,103,0,0},{WM_PAINT,0,0,0},{WM_COMMAND,106,0,0},{WM_PAINT,0,0,0},
 {WM_COMMAND,120,0,0},{WM_PAINT,0,0,0},{WM_COMMAND,121,0,0},{WM_PAINT,0,0,0},
 {WM_COMMAND,122,0,0},{WM_PAINT,0,0,0},{WM_COMMAND,123,0,0},{WM_PAINT,0,0,0},
 {0x201,0,(255<<16)|260,0},{WM_COMMAND,132,0,0},
 {0x201,0,(216<<16)|260,0},{WM_COMMAND,132,0,1},{WM_COMMAND,132,0,0},
 {WM_PAINT,0,0,0},{WM_COMMAND,133,0,0},{WM_COMMAND,104,0,0},{WM_DESTROY,0,0,0}};
 if(sequence>=sizeof(events)/sizeof(events[0]))return 0;
 m->message=events[sequence].msg;m->wparam=events[sequence].wp;m->lparam=events[sequence].lp;depends=events[sequence].dep;sequence++;
 if(m->message==WM_TIMER)tick+=2000;return 1;}
static IPTR WIN fakeDispatch(const MSG*m){
 IPTR result=callback(m->hwnd,m->message,m->wparam,m->lparam);
 if(m->message==WM_PAINT){
  for(U32 id=100;id<=133;id++){if(id>108&&id<120)continue;if(id>123&&id<130)continue;
   DRAWITEMSTRUCT d={0};d.type=4;d.id=id;d.dc=(PTR)1;d.rect=(RECT){0,0,150,42};
   assert(callback(m->hwnd,WM_DRAWITEM,id,(IPTR)&d)==1);
  }
 }
 return result;
}
static void* resolve(const char*n){
#define F(name,fn) if(!strcmp(n,#name))return (void*)fn
 F(ExitProcess,fakeExit);F(RegisterClassExW,fakeRegister);F(CreateWindowExW,fakeCreate);F(GetClientRect,fakeRect);
 F(GetSystemTimes,fakeTimes);F(GlobalMemoryStatusEx,fakeMemory);F(GetNativeSystemInfo,fakeSystem);
 F(GetWindowsDirectoryW,fakeWindows);F(GetLogicalDriveStringsW,fakeDrives);F(GetDriveTypeW,fakeDriveType);F(GetDiskFreeSpaceExW,fakeSpace);
 F(GetTickCount64,fakeTick);F(GetIfTable,fakeInterfaces);F(Process32FirstW,fakeFirst);F(Process32NextW,fakeNext);F(OpenProcess,fakeOpen);
 F(GetProcessMemoryInfo,fakeProcessMem);F(GetProcessTimes,fakeProcessTimes);F(EnumDisplayDevicesW,fakeGPU);F(RegGetValueW,fakeRegistry);
 F(GetLocalTime,fakeClock);F(BeginPaint,fakeBeginPaint);F(DrawTextW,fakeDraw);F(GetSaveFileNameW,fakeSave);F(WriteFile,fakeWrite);
 F(GetMessageW,fakeMessage);F(DispatchMessageW,fakeDispatch);
 F(GetSystemDirectoryW,fakeSystemDirectory);F(LoadLibraryExW,fakeLoad);F(GetProcAddress,fakeProcAddress);F(MultiByteToWideChar,fakeMulti);
 F(CreatePipe,fakePipe);F(CreateProcessW,fakeCreateProcess);F(PeekNamedPipe,fakePeek);F(ReadFile,fakeRead);F(WaitForSingleObject,fakeWait);F(GetExitCodeProcess,fakeExitCode);
 F(OpenSCManagerW,fakeOpenSC);F(EnumServicesStatusExW,fakeEnumSvc);F(OpenServiceW,fakeOpenSvc);F(QueryServiceStatusEx,fakeQuerySvc);F(EnumDependentServicesW,fakeDepend);F(ControlService,fakeControl);F(StartServiceW,fakeStartSvc);F(MessageBoxW,fakeBox);
#undef F
 return (void*)generic;
}
static U16 get16(const unsigned char*p){U16 v;memcpy(&v,p,2);return v;}
static U32 get32(const unsigned char*p){U32 v;memcpy(&v,p,4);return v;}
static U64 get64(const unsigned char*p){U64 v;memcpy(&v,p,8);return v;}
int main(int argc,char**argv){
 assert(argc==2);
 FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);unsigned char *raw=malloc((size_t)size);assert(raw&&fread(raw,1,size,f)==(size_t)size);fclose(f);
 U32 pe=get32(raw+0x3c);unsigned char*opt=raw+pe+24;assert(get16(opt)==0x20b);U32 imageSize=get32(opt+56);
 unsigned char*image=mmap(0,imageSize,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);assert(image!=MAP_FAILED);
 memcpy(image,raw,get32(opt+60));unsigned char*sh=opt+get16(raw+pe+20);
 for(int i=0;i<get16(raw+pe+6);i++,sh+=40){U32 rva=get32(sh+12),n=get32(sh+16),fileoff=get32(sh+20);if(n)memcpy(image+rva,raw+fileoff,n);}
 U64 delta=(U64)(UPTR)image-get64(opt+24);U32 rel=get32(opt+112+5*8),end=rel+get32(opt+116+5*8);
 while(rel<end){U32 rva=get32(image+rel),n=get32(image+rel+4);assert(n>=8);for(U32 i=8;i<n;i+=2){U16 e=get16(image+rel+i);if(e>>12==10){unsigned char*p=image+rva+(e&4095);U64 v=get64(p)+delta;memcpy(p,&v,8);}else assert(e>>12==0);}rel+=n;}
 unsigned char*desc=image+get32(opt+120);int importsCount=0;
 while(get32(desc)){U32 lookup=get32(desc),iat=get32(desc+16);while(get64(image+lookup)){const char*name=(char*)(image+get64(image+lookup)+2);void*fn=resolve(name);memcpy(image+iat,&fn,8);lookup+=8;iat+=8;importsCount++;}desc+=20;}
 assert(importsCount==88);
 void (WIN *start)(void)=(void*)(image+get32(opt+16));
 if(!setjmp(done))start();
 assert(exitStatus==0&&syscalls==2&&draws>50&&reportWrites==1);
 assert(sawCPU&&sawHardware&&sawDiagnostics&&sawProcesses&&sawProcess&&sawReport&&sawSensors&&sawStorage&&sawDrivers&&sawServices&&sawAdvice);
 assert(stops==1&&starts==1&&protectedOpen==0);
 printf("Actual PE code smoke test passed: %d Windows imports mocked, %d UI text draws; all eight pages, sensor/driver/SMART data, PDF export, dependency-blocked and confirmed service actions exercised.\n",importsCount,draws);
 munmap(image,imageSize);free(raw);return 0;
}
