/* PulsePC Desktop: freestanding native Windows x64 application. */
#include <stdint.h>
#include <stddef.h>
#define WIN __attribute__((ms_abi))
typedef void *PTR;
typedef uint16_t W;
typedef uint16_t U16;
typedef uint32_t U32;
typedef uint64_t U64;
typedef int32_t I32;
typedef uintptr_t UPTR;
typedef intptr_t IPTR;
typedef int BOOL;
typedef struct {I32 x,y;} POINT;
typedef struct {I32 left,top,right,bottom;} RECT;
typedef struct {U32 low,high;} FILETIME;
typedef struct {U16 year,month,dow,day,hour,minute,second,ms;} SYSTEMTIME;
typedef struct {U32 length,load;U64 total,available,pageTotal,pageAvailable,virtualTotal,virtualAvailable,extended;} MEMORYSTATUSEX;
typedef struct {U32 arch,pageSize;PTR min,max;UPTR mask;U32 processors,type,granularity;U16 level,revision;} SYSTEM_INFO;
typedef struct {U32 size,usage,pid;UPTR heap;U32 module,threads,parent;I32 priority;U32 flags;W name[260];} PROCESSENTRY32W;
typedef struct {U32 cb,faults;UPTR peak,working,peakpaged,paged,peaknonpaged,nonpaged,pagefile,peakpagefile;} PROCESS_MEMORY_COUNTERS;
typedef struct {U32 cb;W name[32],description[128];U32 flags;W id[128],key[128];} DISPLAY_DEVICEW;
typedef struct {PTR hwnd;U32 message;UPTR wparam;IPTR lparam;U32 time;POINT pt;U32 private;} MSG;
typedef struct {PTR dc;BOOL erase;RECT rect;BOOL restore,incupdate;unsigned char reserved[32];} PAINTSTRUCT;
typedef IPTR (WIN *WNDPROC)(PTR,U32,UPTR,IPTR);
typedef struct {U32 size,style;WNDPROC proc;int classExtra,windowExtra;PTR instance,icon,cursor,background;const W *menu,*name;PTR smallIcon;} WNDCLASSEXW;
typedef struct {POINT reserved,maxSize,maxPosition,minTrack,maxTrack;} MINMAXINFO;
typedef struct {U32 type,id,item,action,state;PTR hwnd,dc;RECT rect;UPTR data;} DRAWITEMSTRUCT;
_Static_assert(sizeof(DRAWITEMSTRUCT)==64,"Owner-draw structure");
typedef struct {U32 size;PTR owner,instance;const W *filter;W *customFilter;U32 maxCustomFilter,filterIndex;W *file;U32 maxFile;W *fileTitle;U32 maxFileTitle;const W *initialDir,*title;U32 flags;U16 fileOffset,fileExtension;const W *defExt;IPTR customData;PTR hook;const W *templateName;PTR reserved;U32 reserved2,flagsEx;} OPENFILENAMEW;
typedef struct {U32 length;PTR descriptor;BOOL inherit;} SECURITY_ATTRIBUTES;
typedef struct {U32 cb;W *reserved,*desktop,*title;U32 x,y,xSize,ySize,xCount,yCount,fill,flags;U16 show,reserved2;unsigned char *reservedBytes;PTR stdIn,stdOut,stdErr;} STARTUPINFOW;
typedef struct {PTR process,thread;U32 processId,threadId;} PROCESS_INFORMATION;
typedef struct {U32 type,state,controls,winExit,serviceExit,checkPoint,waitHint;} SERVICE_STATUS;
typedef struct {U32 type,state,controls,winExit,serviceExit,checkPoint,waitHint,pid,flags;} SERVICE_STATUS_PROCESS;
typedef struct {W *name,*display;SERVICE_STATUS_PROCESS status;} ENUM_SERVICE_STATUS_PROCESSW;
_Static_assert(sizeof(STARTUPINFOW)==104,"STARTUPINFO layout");
_Static_assert(sizeof(ENUM_SERVICE_STATUS_PROCESSW)==56,"Service enum layout");
typedef struct {W name[256];U32 index,type,mtu,speed,macLength;unsigned char mac[8];U32 admin,oper,lastChange,inOctets,inUcast,inNUcast,inDiscards,inErrors,inUnknown,outOctets,outUcast,outNUcast,outDiscards,outErrors,outQLen,descrLength;unsigned char descr[256];} MIB_IFROW;
typedef struct {U32 count;MIB_IFROW rows[1];} MIB_IFTABLE;
_Static_assert(sizeof(MIB_IFROW)==860,"MIB row size");
_Static_assert(sizeof(PROCESSENTRY32W)==568,"Process struct size");
_Static_assert(sizeof(OPENFILENAMEW)==152,"Save struct size");
_Static_assert(sizeof(DISPLAY_DEVICEW)==840,"Display struct size");
_Static_assert(sizeof(MEMORYSTATUSEX)==64,"Memory struct size");
_Static_assert(sizeof(WNDCLASSEXW)==80,"Window class struct size");
#define API(dll,ret,name,args) ret (WIN *name) args;
#define END(dll) PTR end_##dll;
struct Imports {
#include "imports.inc"
};
#undef API
#undef END
static volatile struct Imports imports __attribute__((section(".winimp"),used))={.end_kernel32=(PTR)1};
static unsigned char reserved_imports[16384] __attribute__((section(".imptab"),used))={1};
#define A imports
#define INVALID_HANDLE ((PTR)(IPTR)-1)
#define HKEY_LOCAL_MACHINE ((PTR)(IPTR)(I32)0x80000002u)
#define RGB(r,g,b) ((U32)((r)|((g)<<8)|((b)<<16)))
#define BG RGB(12,19,31)
#define SIDEBAR RGB(17,26,40)
#define CARD RGB(21,32,49)
#define CARD2 RGB(25,38,57)
#define NAVY RGB(10,16,27)
#define TEXT RGB(238,244,252)
#define MUTED RGB(151,168,190)
#define LINE RGB(41,57,77)
#define TEAL RGB(69,220,181)
#define BLUE RGB(106,165,255)
#define WARN RGB(246,187,103)
#define RED RGB(255,130,143)
#define PURPLE RGB(169,155,255)
#define DARKTEAL RGB(25,59,58)
#define DARKBLUE RGB(26,45,71)
#define DARKPURPLE RGB(45,40,75)
#define SIDE 214
#define PAD 26
#define GAP 14
#define WM_DRAWITEM 43
#define WM_CTLCOLOREDIT 0x133
#define WM_CTLCOLORSTATIC 0x138
#define WM_CREATE 1
#define WM_DESTROY 2
#define WM_SIZE 5
#define WM_PAINT 15
#define WM_ERASEBKGND 20
#define WM_GETMINMAXINFO 36
#define WM_COMMAND 273
#define WM_TIMER 275
#define WM_MOUSEWHEEL 522
#define WS_OVERLAPPEDWINDOW 0x00CF0000u
#define WS_CHILD 0x40000000u
#define WS_VISIBLE 0x10000000u
#define WS_TABSTOP 0x00010000u
#define WS_BORDER 0x00800000u
#define DT_LEFT 0
#define DT_CENTER 1
#define DT_RIGHT 2
#define DT_VCENTER 4
#define DT_SINGLELINE 32
#define DT_NOPREFIX 0x800
#define DT_END_ELLIPSIS 0x8000
#define MAX_PROCS 1024
#define MAX_DRIVES 26
#define MAX_GPU 8
#define HISTORY 60
#define MAX_IF 256

void *memset(void *destination,int c,size_t n){unsigned char *d=destination;for(size_t i=0;i<n;i++)d[i]=(unsigned char)c;return d;}
void *memcpy(void *destination,const void *source,size_t n){unsigned char*d=destination;const unsigned char*s=source;for(size_t i=0;i<n;i++)d[i]=s[i];return d;}
static int min(int a,int b){return a<b?a:b;} static int max(int a,int b){return a>b?a:b;}
static int length(const W*s){int n=0;while(s[n])n++;return n;}
static void copy(W*d,int cap,const W*s){int n=0;if(cap<=0)return;while(n<cap-1&&s[n]){d[n]=s[n];n++;}d[n]=0;}
static void append(W*d,int cap,const W*s){int n=length(d);if(n<cap)copy(d+n,cap-n,s);}
static void num(W*d,int cap,U64 n){W b[24];int pos=0;do{b[pos++]=(W)(L'0'+n%10);n/=10;}while(n&&pos<23);while(pos>0){W one[2]={b[--pos],0};append(d,cap,one);}}
static void pair(W*d,int cap,const W*a,const W*b){copy(d,cap,a);append(d,cap,b);}
static void pct(W*d,int cap,int p){d[0]=0;if(p<0){copy(d,cap,L"Unavailable");return;}num(d,cap,(U64)p);append(d,cap,L"%");}
static void units(W*d,int cap,U64 bytes){const W *suffix=L" B";U64 divisor=1;d[0]=0;if(bytes>=1099511627776ULL){divisor=1099511627776ULL;suffix=L" TiB";}else if(bytes>=1073741824ULL){divisor=1073741824ULL;suffix=L" GiB";}else if(bytes>=1048576ULL){divisor=1048576ULL;suffix=L" MiB";}else if(bytes>=1024){divisor=1024;suffix=L" KiB";}num(d,cap,bytes/divisor);if(divisor>1){append(d,cap,L".");num(d,cap,((bytes%divisor)*10)/divisor);}append(d,cap,suffix);}
static void rate_label(W*d,int cap,U64 bytes,int ok){if(!ok)copy(d,cap,L"Unavailable");else{units(d,cap,bytes);append(d,cap,L"/s");}}
static U64 ft(FILETIME t){return ((U64)t.high<<32)|t.low;}
static U64 delta32(U32 current,U32 old){if(current>=old)return current-old;if(old>0xf0000000u&&current<0x10000000u)return (U64)(U32)(current-old);return 0;}
static W lower(W c){return c>=L'A'&&c<=L'Z'?c+32:c;}
static int contains(const W *s,const W *q){if(!*q)return 1;for(int i=0;s[i];i++){int j=0;while(q[j]&&s[i+j]&&lower(q[j])==lower(s[i+j]))j++;if(!q[j])return 1;}return 0;}
static int status(int p,int warn,int danger){if(p<0)return 3;if(p>=danger)return 2;if(p>=warn)return 1;return 0;}
static const W *status_text(int s){return s==0?L"Normal":s==1?L"Attention":s==2?L"High / warning":L"Unavailable";}
static U32 status_color(int s){return s==0?TEAL:s==1?WARN:s==2?RED:MUTED;}

typedef struct {W root[4];U64 total,free;int pct;} Drive;
typedef struct {U32 index,rx,tx;} NetPrev;
typedef struct {U32 pid;W name[260];U64 mem,ticks,created;int cpu,memOk,timeOk;} Proc;
static Drive drives[MAX_DRIVES];static int driveCount,primaryDrive=-1;
static W cpuName[160],osName[100],osBuild[40],pcModel[140],gpuNames[MAX_GPU][128];
static int gpuCount,cores,ramPct=-1,cpuPct=-1,networkOK,networkRateOK,adapterCount=-1;
static U64 ramTotal,ramAvail,prevIdle,prevTotal,netTime,rxRate,txRate,uptimeMs;
static int firstCPU=1,historyCPU[HISTORY],historyRAM[HISTORY],historyCount;
static NetPrev prevIf[MAX_IF];static int prevIfCount;
static U64 ifBuffer[8192];
static Proc processes[MAX_PROCS],oldProcesses[MAX_PROCS];static int procCount,oldCount,procSort,procOffset,procScanned,procTrunc;
static U64 procTime;
static W processQuery[80];
static PTR mainWindow,instance,fontSmall,fontNormal,fontMedium,fontTitle,fontBig,fontHero,buttons[9],extraNav[4],btnRefresh,btnAdvice,btnStop,btnStart,searchBox,editBrush;
static int page,diagnosticsDone,clientW=1210,clientH=770;
static W diagnosticTime[50];
static int diagCPU=-1,diagRAM=-1,diagAdapter=-1,diagDriveCount;
static Drive diagDrives[MAX_DRIVES];
static W report[32000],pathBuffer[1024];
#include "advanced.inc"
static void registry(const W*key,const W*value,W*out,int cap){
 U32 size=(U32)(cap*sizeof(W));out[0]=0;
 if(A.RegGetValueW(HKEY_LOCAL_MACHINE,key,value,2,0,out,&size)!=0)out[0]=0;
 out[cap-1]=0;
}
static void collect_hardware(void){
 SYSTEM_INFO info={0};A.GetNativeSystemInfo(&info);cores=(int)info.processors;
 registry(L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",L"ProcessorNameString",cpuName,160);
 if(!cpuName[0])copy(cpuName,160,L"Processor name unavailable");
 registry(L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",L"ProductName",osName,100);
 registry(L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",L"CurrentBuildNumber",osBuild,40);
 /* ProductName can still say Windows 10 on Windows 11; report build rather than claiming an edition. */
 registry(L"HARDWARE\\DESCRIPTION\\System\\BIOS",L"SystemProductName",pcModel,140);
 if(!pcModel[0])copy(pcModel,140,L"Unavailable");
 for(U32 i=0;i<MAX_GPU;i++){DISPLAY_DEVICEW d={0};d.cb=sizeof(d);if(!A.EnumDisplayDevicesW(0,i,&d,0))break;if((d.flags&8u)||!d.description[0])continue;copy(gpuNames[gpuCount++],128,d.description);}
}
static void sample_drives(void){
 W list[128],windows[260];driveCount=0;primaryDrive=-1;
 U32 n=A.GetLogicalDriveStringsW(128,list);if(!n||n>=128)return;
 windows[0]=0;A.GetWindowsDirectoryW(windows,260);
 for(W*p=list;*p && driveCount<MAX_DRIVES;p+=length(p)+1){
  U32 type=A.GetDriveTypeW(p);if(type!=2&&type!=3)continue;U64 avail,total,free;
  if(!A.GetDiskFreeSpaceExW(p,&avail,&total,&free)||!total)continue;
  Drive*d=&drives[driveCount];copy(d->root,4,p);d->total=total;d->free=avail<total?avail:total;d->pct=(int)((total-d->free)*100/total);
  if(lower(p[0])==lower(windows[0]))primaryDrive=driveCount;
  driveCount++;
 }
 if(primaryDrive<0&&driveCount)primaryDrive=0;
}
static void sample_network(void){
 U32 size=sizeof(ifBuffer);U64 now=A.GetTickCount64();
 if(A.GetIfTable(ifBuffer,&size,0)!=0){networkOK=networkRateOK=0;adapterCount=-1;prevIfCount=0;return;}
 MIB_IFTABLE*t=(MIB_IFTABLE*)ifBuffer;
 U32 count=t->count;
 if((U64)count*sizeof(MIB_IFROW)+4>sizeof(ifBuffer)){networkOK=networkRateOK=0;adapterCount=-1;prevIfCount=0;return;}
 NetPrev next[MAX_IF];int nextCount=0;U64 rx=0,tx=0;adapterCount=0;
 for(U32 i=0;i<count;i++){
  MIB_IFROW*r=&t->rows[i];if(r->type==24||r->type==131)continue;
  if(r->oper==4||r->oper==5)adapterCount++;
  for(int j=0;j<prevIfCount;j++)if(prevIf[j].index==r->index){rx+=delta32(r->inOctets,prevIf[j].rx);tx+=delta32(r->outOctets,prevIf[j].tx);break;}
  if(nextCount<MAX_IF)next[nextCount++]=(NetPrev){r->index,r->inOctets,r->outOctets};
 }
 networkRateOK=networkOK&&now>netTime;networkOK=1;
 if(networkRateOK){rxRate=rx*1000/(now-netTime);txRate=tx*1000/(now-netTime);}
 memcpy(prevIf,next,(size_t)nextCount*sizeof(NetPrev));prevIfCount=nextCount;netTime=now;
}
static void sample_processes(void){
 U64 now=A.GetTickCount64(),elapsed=now-procTime;procTime=now;
 oldCount=procCount;memcpy(oldProcesses,processes,(size_t)oldCount*sizeof(Proc));procCount=0;
 PTR snap=A.CreateToolhelp32Snapshot(2,0);
 if(snap==INVALID_HANDLE||!snap){procScanned=0;return;}
 procScanned=1;procTrunc=0;PROCESSENTRY32W e={0};e.size=sizeof(e);
 BOOL have=A.Process32FirstW(snap,&e);
 while(have&&procCount<MAX_PROCS){
  Proc*p=&processes[procCount++];memset(p,0,sizeof(*p));p->pid=e.pid;p->cpu=-1;copy(p->name,260,e.name);
  PTR handle=A.OpenProcess(0x1010,0,e.pid);
  if(!handle)handle=A.OpenProcess(0x1000,0,e.pid);
  if(handle){
   PROCESS_MEMORY_COUNTERS m={0};m.cb=sizeof(m);if(A.GetProcessMemoryInfo(handle,&m,sizeof(m))){p->mem=m.working;p->memOk=1;}
   FILETIME c,x,k,u;if(A.GetProcessTimes(handle,&c,&x,&k,&u)){p->created=ft(c);p->ticks=ft(k)+ft(u);p->timeOk=1;
    if(elapsed&&cores>0)for(int j=0;j<oldCount;j++)if(oldProcesses[j].pid==p->pid&&oldProcesses[j].timeOk&&oldProcesses[j].created==p->created&&p->ticks>=oldProcesses[j].ticks){
      U64 amount=(p->ticks-oldProcesses[j].ticks)*100/(elapsed*10000ULL*(U64)cores);p->cpu=(int)(amount>100?100:amount);break;}}
   A.CloseHandle(handle);
  }
  e.size=sizeof(e);have=A.Process32NextW(snap,&e);
 }
 if(have)procTrunc=1;
 A.CloseHandle(snap);
}
static void sample(void){
 FILETIME i,k,u;if(A.GetSystemTimes(&i,&k,&u)){
  U64 idle=ft(i),total=ft(k)+ft(u);
  if(!firstCPU&&total>prevTotal&&idle>=prevIdle){U64 t=total-prevTotal,d=idle-prevIdle;cpuPct=d<=t?(int)((t-d)*100/t):-1;}else cpuPct=-1;
  firstCPU=0;prevIdle=idle;prevTotal=total;
 }else{cpuPct=-1;firstCPU=1;}
 MEMORYSTATUSEX m={0};m.length=sizeof(m);
 if(A.GlobalMemoryStatusEx(&m)){ramPct=(int)m.load;ramTotal=m.total;ramAvail=m.available;}else{ramPct=-1;ramTotal=ramAvail=0;}
 uptimeMs=A.GetTickCount64();sample_drives();sample_network();sample_processes();sample_gpu();collector_tick();
 if(historyCount==HISTORY){for(int j=1;j<HISTORY;j++){historyCPU[j-1]=historyCPU[j];historyRAM[j-1]=historyRAM[j];}historyCount--;}
 historyCPU[historyCount]=cpuPct;historyRAM[historyCount]=ramPct;historyCount++;
}
static void clock_text(W*b,int cap){
 SYSTEMTIME t;A.GetLocalTime(&t);b[0]=0;num(b,cap,t.year);append(b,cap,L"-");if(t.month<10)append(b,cap,L"0");num(b,cap,t.month);append(b,cap,L"-");if(t.day<10)append(b,cap,L"0");num(b,cap,t.day);append(b,cap,L" ");
 if(t.hour<10)append(b,cap,L"0");
 num(b,cap,t.hour);append(b,cap,L":");if(t.minute<10)append(b,cap,L"0");num(b,cap,t.minute);append(b,cap,L":");if(t.second<10)append(b,cap,L"0");num(b,cap,t.second);
}
static void run_checks(void){
 diagnosticsDone=1;diagCPU=cpuPct;diagRAM=ramPct;diagAdapter=adapterCount;diagDriveCount=driveCount;memcpy(diagDrives,drives,(size_t)driveCount*sizeof(Drive));clock_text(diagnosticTime,50);snapshot_checks();
}
#include "report.inc"
/* Native dark UI. All controls are genuine Win32 controls; buttons are
   owner-drawn so their appearance does not resemble default grey buttons. */
static int mx(void){return SIDE+PAD;}
static int mw(void){return clientW-SIDE-2*PAD;}
static int floorY(void){return clientH-39;}
static void fill(PTR dc,int x,int y,int w,int h,U32 color){
 if(w<=0||h<=0)return;
 RECT r={x,y,x+w,y+h};PTR b=A.CreateSolidBrush(color);if(b){A.FillRect(dc,&r,b);A.DeleteObject(b);}
}
static void line(PTR dc,int x,int y,int x2,int y2,U32 color,int width){
 PTR p=A.CreatePen(0,width,color);if(!p)return;PTR old=A.SelectObject(dc,p);A.MoveToEx(dc,x,y,0);A.LineTo(dc,x2,y2);A.SelectObject(dc,old);A.DeleteObject(p);
}
static void rounded(PTR dc,int x,int y,int w,int h,int radius,U32 bg,U32 edge){
 if(w<=0||h<=0)return;
 PTR b=A.CreateSolidBrush(bg),p=A.CreatePen(0,1,edge);
 if(b&&p){PTR ob=A.SelectObject(dc,b),op=A.SelectObject(dc,p);A.RoundRect(dc,x,y,x+w,y+h,radius*2,radius*2);A.SelectObject(dc,op);A.SelectObject(dc,ob);}
 if(p)A.DeleteObject(p);
 if(b)A.DeleteObject(b);
}
static void dot(PTR dc,int x,int y,int size,U32 c){
 PTR b=A.CreateSolidBrush(c),p=A.CreatePen(0,1,c);
 if(b&&p){PTR ob=A.SelectObject(dc,b),op=A.SelectObject(dc,p);A.Ellipse(dc,x,y,x+size,y+size);A.SelectObject(dc,op);A.SelectObject(dc,ob);}
 if(p)A.DeleteObject(p);
 if(b)A.DeleteObject(b);
}
static void text(PTR dc,int x,int y,int w,int h,const W*s,PTR font,U32 color,U32 align){
 if(w<1||h<1)return;
 RECT r={x,y,x+w,y+h};PTR old=A.SelectObject(dc,font);A.SetTextColor(dc,color);A.SetBkMode(dc,1);A.DrawTextW(dc,s,-1,&r,align|DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS);A.SelectObject(dc,old);
}
static void wrap_text(PTR dc,int x,int y,int w,int h,const W*s,PTR font,U32 color){
 if(w<1||h<1)return;
 RECT r={x,y,x+w,y+h};PTR old=A.SelectObject(dc,font);A.SetTextColor(dc,color);A.SetBkMode(dc,1);A.DrawTextW(dc,s,-1,&r,0x10|DT_NOPREFIX|DT_END_ELLIPSIS);A.SelectObject(dc,old);
}
static void panel(PTR dc,int x,int y,int w,int h){rounded(dc,x,y,w,h,12,CARD,LINE);}
static void track(PTR dc,int x,int y,int w,int p,U32 color){
 if(w<=0)return;
 rounded(dc,x,y,w,7,3,LINE,LINE);
 if(p>0){int pw=max(4,w*min(p,100)/100);rounded(dc,x,y,min(w,pw),7,3,color,color);}
}
static void icon(PTR dc,int type,int x,int y,U32 color){
 /* 20px line icons, designed for this application's navigation and status. */
 if(type==0){rounded(dc,x+2,y+2,7,7,1,color,color);rounded(dc,x+12,y+2,7,7,1,color,color);rounded(dc,x+2,y+12,7,7,1,color,color);rounded(dc,x+12,y+12,7,7,1,color,color);}
 else if(type==1){line(dc,x+4,y+4,x+17,y+4,color,2);line(dc,x+17,y+4,x+17,y+17,color,2);line(dc,x+17,y+17,x+4,y+17,color,2);line(dc,x+4,y+17,x+4,y+4,color,2);for(int i=7;i<=15;i+=4){line(dc,x+i,y+1,x+i,y+4,color,1);line(dc,x+i,y+17,x+i,y+20,color,1);line(dc,x+1,y+i,x+4,y+i,color,1);line(dc,x+17,y+i,x+20,y+i,color,1);}line(dc,x+7,y+11,x+14,y+11,color,2);}
 else if(type==2){line(dc,x+1,y+11,x+6,y+11,color,2);line(dc,x+6,y+11,x+9,y+4,color,2);line(dc,x+9,y+4,x+13,y+17,color,2);line(dc,x+13,y+17,x+16,y+11,color,2);line(dc,x+16,y+11,x+20,y+11,color,2);}
 else if(type==3){for(int i=4;i<=16;i+=6){dot(dc,x+1,y+i,3,color);line(dc,x+7,y+i+1,x+19,y+i+1,color,2);}}
 else if(type==4){line(dc,x+10,y+2,x+10,y+13,color,2);line(dc,x+5,y+8,x+10,y+13,color,2);line(dc,x+10,y+13,x+15,y+8,color,2);line(dc,x+3,y+15,x+3,y+18,color,2);line(dc,x+3,y+18,x+17,y+18,color,2);line(dc,x+17,y+18,x+17,y+15,color,2);}
 else if(type==5){line(dc,x+10,y+2,x+10,y+18,color,2);line(dc,x+4,y+12,x+10,y+18,color,2);line(dc,x+10,y+18,x+16,y+12,color,2);}
 else if(type==6){line(dc,x+10,y+2,x+10,y+18,color,2);line(dc,x+4,y+8,x+10,y+2,color,2);line(dc,x+10,y+2,x+16,y+8,color,2);}
 else if(type==8){line(dc,x+1,y+5,x+20,y+5,color,2);line(dc,x+1,y+5,x+1,y+15,color,2);line(dc,x+20,y+5,x+20,y+15,color,2);line(dc,x+1,y+15,x+20,y+15,color,2);for(int i=4;i<18;i+=5){fill(dc,x+i,y+8,3,4,color);line(dc,x+i,y+15,x+i,y+18,color,1);}}
 else if(type==9){line(dc,x+2,y+4,x+18,y+4,color,2);line(dc,x+18,y+4,x+18,y+16,color,2);line(dc,x+18,y+16,x+2,y+16,color,2);line(dc,x+2,y+16,x+2,y+4,color,2);line(dc,x+2,y+12,x+18,y+12,color,1);dot(dc,x+14,y+7,3,color);}
 else if(type==10){PTR p=A.CreatePen(0,2,color),b=A.CreateSolidBrush(CARD2);if(p&&b){PTR op=A.SelectObject(dc,p),ob=A.SelectObject(dc,b);A.Ellipse(dc,x+1,y+1,x+14,y+14);A.SelectObject(dc,ob);A.SelectObject(dc,op);}if(p)A.DeleteObject(p);if(b)A.DeleteObject(b);line(dc,x+12,y+12,x+19,y+19,color,2);}
 else {line(dc,x+3,y+11,x+8,y+16,color,2);line(dc,x+8,y+16,x+18,y+5,color,2);}
}
static void page_title(PTR dc,const W*h,const W*sub){
 int x=mx(),w=mw();text(dc,x,22,w-(page==2?428:page>=4?280:164),42,h,fontHero,TEXT,DT_LEFT);
 text(dc,x,68,w-15,23,sub,fontNormal,MUTED,DT_LEFT);
}
static void metric(PTR dc,int x,int y,int w,int h,int p,const W*title,const W*detail,U32 color,U32 tint,int ico){
 W b[40];panel(dc,x,y,w,h);
 rounded(dc,x+w-56,y+15,38,38,9,tint,tint);icon(dc,ico,x+w-47,y+24,color);
 text(dc,x+18,y+13,w-82,24,title,fontMedium,MUTED,DT_LEFT);
 if(p<0)copy(b,40,L"—");else pct(b,40,p);text(dc,x+18,y+44,w-36,49,b,fontBig,TEXT,DT_LEFT);
 track(dc,x+18,y+h-47,w-36,p,color);
 text(dc,x+18,y+h-33,w-36,24,detail,fontSmall,MUTED,DT_LEFT);
}
static void row_value(PTR dc,int x,int y,int w,const W*label,const W*value,int divider){
 text(dc,x,y,w*54/100,30,label,fontSmall,MUTED,DT_LEFT);
 text(dc,x+w*54/100,y,w-w*54/100,30,value,fontNormal,TEXT,DT_RIGHT);
 if(divider)line(dc,x,y+34,x+w,y+34,LINE,1);
}
static void chart_fill(PTR dc,int left,int right,int top,int bottom,int*data,U32 color){
 POINT pts[HISTORY+2];int n=0,start=0;
 /* Fill only the final contiguous observed segment, not unsampled history. */
 for(int i=0;i<historyCount;i++)if(data[i]<0)start=i+1;
 if(historyCount-start<2)return;
 int first=right-(historyCount-1-start)*(right-left)/(HISTORY-1);
 pts[n++]=(POINT){first,bottom};
 for(int i=start;i<historyCount;i++)pts[n++]=(POINT){right-(historyCount-1-i)*(right-left)/(HISTORY-1),bottom-(bottom-top)*min(100,max(0,data[i]))/100};
 pts[n++]=(POINT){right,bottom};
 PTR b=A.CreateSolidBrush(color),p=A.CreatePen(0,1,color);
 if(b&&p){PTR ob=A.SelectObject(dc,b),op=A.SelectObject(dc,p);A.Polygon(dc,pts,n);A.SelectObject(dc,op);A.SelectObject(dc,ob);}
 if(b)A.DeleteObject(b);
 if(p)A.DeleteObject(p);
}
static void chart(PTR dc,int x,int y,int w,int h){
 panel(dc,x,y,w,h);
 text(dc,x+18,y+14,w-160,28,L"Resource history",fontMedium,TEXT,DT_LEFT);
 text(dc,x+18,y+43,w-36,21,L"CPU and RAM • last two minutes",fontSmall,MUTED,DT_LEFT);
 dot(dc,x+w-132,y+25,8,TEAL);text(dc,x+w-118,y+14,49,29,L"CPU",fontSmall,MUTED,DT_LEFT);
 dot(dc,x+w-69,y+25,8,PURPLE);text(dc,x+w-55,y+14,43,29,L"RAM",fontSmall,MUTED,DT_LEFT);
 int left=x+58,right=x+w-20,top=y+80,bottom=y+h-36;W b[20];
 if(bottom<=top+15)return;
 chart_fill(dc,left,right,top,bottom,historyRAM,RGB(35,36,63));
 chart_fill(dc,left,right,top,bottom,historyCPU,RGB(20,54,52));
 for(int n=0;n<=4;n++){
  int v=n*25,yy=bottom-(bottom-top)*v/100;pct(b,20,v);
  text(dc,x+10,yy-10,39,20,b,fontSmall,MUTED,DT_RIGHT);
  line(dc,left,yy,right,yy,LINE,1);
 }
 for(int j=0;j<=4;j++){int xx=left+(right-left)*j/4;line(dc,xx,top,xx,bottom,RGB(34,48,66),1);}
 for(int which=0;which<2;which++){
  int px=0,py=0,valid=0;int lastx=0,lasty=0;
  for(int i=0;i<historyCount;i++){
    int p=which?historyRAM[i]:historyCPU[i],xx=right-(historyCount-1-i)*(right-left)/(HISTORY-1);
    if(p<0){valid=0;continue;}
    int yy=bottom-(bottom-top)*min(100,max(0,p))/100;
    if(valid)line(dc,px,py,xx,yy,which?PURPLE:TEAL,3);
    px=lastx=xx;py=lasty=yy;valid=1;
  }
  if(valid)dot(dc,lastx-4,lasty-4,8,which?PURPLE:TEAL);
 }
 text(dc,left,bottom+8,100,19,L"120s ago",fontSmall,MUTED,DT_LEFT);
 text(dc,right-50,bottom+8,50,19,L"Now",fontSmall,MUTED,DT_RIGHT);
 if(historyCount<2)text(dc,left,top,right-left,bottom-top,L"Waiting for next sample…",fontNormal,MUTED,DT_CENTER);
}
static void rate_card(PTR dc,int x,int y,int w,int h,const W*label,U64 rate,int good,int ico,U32 color,U32 tint){
 W b[64];panel(dc,x,y,w,h);
 rounded(dc,x+16,y+15,35,35,9,tint,tint);icon(dc,ico,x+23,y+22,color);
 text(dc,x+62,y+12,w-80,22,label,fontSmall,MUTED,DT_LEFT);
 rate_label(b,64,rate,good);text(dc,x+62,y+37,w-80,35,b,fontTitle,TEXT,DT_LEFT);
}
static void overview(PTR dc){
 page_title(dc,L"Overview",L"Real-time performance and resource usage");
 int x=mx(),w=mw(),cardw=(w-2*GAP)/3,y=106;W b[250],v[100];
 metric(dc,x,y,cardw,145,cpuPct,L"CPU utilization",cpuName,TEAL,DARKTEAL,1);
 if(ramPct>=0){units(b,250,ramTotal-ramAvail);append(b,250,L" used of ");units(v,100,ramTotal);append(b,250,v);}else copy(b,250,L"Memory readings unavailable");
 metric(dc,x+cardw+GAP,y,cardw,145,ramPct,L"Memory usage",b,PURPLE,DARKPURPLE,8);
 int dx=x+2*(cardw+GAP),dw=w-2*(cardw+GAP);
 if(primaryDrive>=0){Drive*d=&drives[primaryDrive];copy(b,250,d->root);append(b,250,L"  •  ");units(v,100,d->free);append(b,250,v);append(b,250,L" free");metric(dc,dx,y,dw,145,d->pct,L"System drive",b,BLUE,DARKBLUE,9);}
 else metric(dc,dx,y,dw,145,-1,L"System drive",L"No accessible volume",BLUE,DARKBLUE,9);
 int rowY=265,netH=96,netY=floorY()-netH,chartH=netY-GAP-rowY;
 int side=max(235,w*32/100),chartW=w-side-GAP,sx=x+chartW+GAP;
 chart(dc,x,rowY,chartW,chartH);panel(dc,sx,rowY,side,chartH);
 text(dc,sx+18,rowY+14,side-36,28,L"System overview",fontMedium,TEXT,DT_LEFT);
 text(dc,sx+18,rowY+43,side-36,21,L"Current workstation",fontSmall,MUTED,DT_LEFT);
 b[0]=0;num(b,250,(U64)cores);row_value(dc,sx+18,rowY+75,side-36,L"Logical cores",b,1);
 U64 minutes=uptimeMs/60000;b[0]=0;if(minutes>=1440){num(b,250,minutes/1440);append(b,250,L"d ");}num(b,250,minutes%1440/60);append(b,250,L"h ");num(b,250,minutes%60);append(b,250,L"m");
 row_value(dc,sx+18,rowY+114,side-36,L"Uptime",b,1);
 if(adapterCount<0)copy(b,250,L"Unavailable");else{b[0]=0;num(b,250,(U64)adapterCount);}
 row_value(dc,sx+18,rowY+153,side-36,L"Active interfaces",b,chartH>=240);
 if(chartH>=240){b[0]=0;append(b,250,L"Build ");append(b,250,osBuild[0]?osBuild:L"—");row_value(dc,sx+18,rowY+192,side-36,L"Windows",b,chartH>=280);}
 if(chartH>=280){b[0]=0;if(procScanned){num(b,250,(U64)procCount);if(procTrunc)append(b,250,L"+");}else copy(b,250,L"Unavailable");row_value(dc,sx+18,rowY+231,side-36,L"Processes",b,chartH>=320);}
 if(chartH>=320){if(ramPct>=0)units(b,250,ramAvail);else copy(b,250,L"Unavailable");row_value(dc,sx+18,rowY+270,side-36,L"RAM available",b,chartH>=360);}
 if(chartH>=360){b[0]=0;num(b,250,(U64)driveCount);row_value(dc,sx+18,rowY+309,side-36,L"Local volumes",b,0);}
 int nw=(w-GAP)/2;
 rate_card(dc,x,netY,nw,netH,L"Receive • network",rxRate,networkRateOK,5,TEAL,DARKTEAL);
 rate_card(dc,x+nw+GAP,netY,w-nw-GAP,netH,L"Send • network",txRate,networkRateOK,6,BLUE,DARKBLUE);
}
static void hardware(PTR dc){
 page_title(dc,L"Hardware",L"Detected Windows components and local storage");
 int x=mx(),w=mw(),half=(w-GAP)/2,y=106,h=200;W b[200];
 panel(dc,x,y,half,h);text(dc,x+18,y+14,half-36,26,L"Processor & system",fontMedium,TEXT,DT_LEFT);
 rounded(dc,x+18,y+51,43,43,11,DARKTEAL,DARKTEAL);icon(dc,1,x+29,y+62,TEAL);
 wrap_text(dc,x+73,y+47,half-91,44,cpuName,fontMedium,TEXT);
 b[0]=0;num(b,200,(U64)cores);append(b,200,L" logical processors");
 text(dc,x+73,y+87,half-91,19,b,fontSmall,MUTED,DT_LEFT);
 line(dc,x+18,y+108,x+half-18,y+108,LINE,1);
 pair(b,200,L"Build ",osBuild[0]?osBuild:L"Unavailable");row_value(dc,x+18,y+119,half-36,L"Windows",b,0);
 text(dc,x+18,y+163,half-36,25,pcModel,fontSmall,MUTED,DT_LEFT);
 int gx=x+half+GAP,gw=w-half-GAP;
 panel(dc,gx,y,gw,h);text(dc,gx+18,y+14,gw-36,26,L"Graphics & memory",fontMedium,TEXT,DT_LEFT);
 units(b,200,ramTotal);text(dc,gx+18,y+49,gw-36,43,ramTotal?b:L"Unavailable",fontBig,TEXT,DT_LEFT);
 text(dc,gx+18,y+92,gw-36,22,L"Installed physical memory",fontSmall,MUTED,DT_LEFT);
 line(dc,gx+18,y+126,gx+gw-18,y+126,LINE,1);
 if(gpuCount)for(int i=0;i<min(gpuCount,2);i++)text(dc,gx+18,y+136+i*24,gw-36,23,gpuNames[i],fontNormal,TEXT,DT_LEFT);
 else text(dc,gx+18,y+141,gw-36,24,L"Display adapter unavailable",fontNormal,MUTED,DT_LEFT);
 int sy=y+h+GAP,sh=floorY()-sy;
 panel(dc,x,sy,w,sh);text(dc,x+18,sy+14,w-36,27,L"Storage volumes",fontMedium,TEXT,DT_LEFT);
 text(dc,x+18,sy+44,w-36,23,L"Capacity check only • physical health and temperature unavailable",fontSmall,MUTED,DT_LEFT);
 int rows=max(0,(sh-77)/43);
 if(!driveCount)text(dc,x+18,sy+79,w-36,28,L"No accessible local volumes",fontNormal,MUTED,DT_LEFT);
 for(int i=0;i<min(driveCount,rows);i++){
  Drive*d=&drives[i];int yy=sy+74+i*43;W cap[100];
  text(dc,x+18,yy,50,30,d->root,fontMedium,TEXT,DT_LEFT);
  int tw=max(85,w*37/100);
  track(dc,x+80,yy+12,tw,d->pct,BLUE);
  pct(b,200,d->pct);append(b,200,L" used");text(dc,x+92+tw,yy,105,30,b,fontSmall,MUTED,DT_LEFT);
  units(cap,100,d->free);append(cap,100,L" free of ");W total[40];units(total,40,d->total);append(cap,100,total);
  text(dc,x+w-244,yy,226,30,cap,fontSmall,TEXT,DT_RIGHT);
  if(i<min(driveCount,rows)-1)line(dc,x+18,yy+38,x+w-18,yy+38,LINE,1);
 }
 if(driveCount>rows)text(dc,x+18,sy+sh-25,w-36,22,L"Other volumes appear in the exported report.",fontSmall,MUTED,DT_LEFT);
}
static void check_row(PTR dc,int x,int w,int y,const W*label,int st,const W*detail){
 int bw=118;line(dc,x+18,y,x+w-18,y,LINE,1);
 text(dc,x+18,y+3,w*41/100-22,36,label,fontNormal,TEXT,DT_LEFT);
 text(dc,x+w*41/100,y+3,w*30/100,36,detail,fontNormal,MUTED,DT_LEFT);
 U32 c=status_color(st),tint=st==0?DARKTEAL:st==1?RGB(66,48,29):st==2?RGB(65,34,47):CARD2;
 rounded(dc,x+w-18-bw,y+9,bw,23,10,tint,tint);
 text(dc,x+w-18-bw+4,y+9,bw-8,23,status_text(st),fontSmall,c,DT_CENTER);
}
static void diagnostic(PTR dc){
 page_title(dc,L"Diagnostics",L"Current snapshot and rule-based troubleshooting recommendations");
 int x=mx(),w=mw();W b[220];
 if(!diagnosticsDone){panel(dc,x,106,w,150);text(dc,x+18,125,w-36,34,L"Select Run checks to collect a snapshot.",fontNormal,MUTED,DT_LEFT);return;}
 int counts[4]={0,0,0,0};for(int i=0;i<checkCount;i++)counts[checkList[i].state]++;
 int cw=(w-3*GAP)/4;const W*labels[4]={L"Normal",L"Attention",L"High / warning",L"Unavailable"};
 for(int i=0;i<4;i++){int xx=x+i*(cw+GAP),ww=i==3?w-3*(cw+GAP):cw;panel(dc,xx,106,ww,91);dot(dc,xx+16,122,8,status_color(i));text(dc,xx+30,113,ww-44,25,labels[i],fontSmall,MUTED,DT_LEFT);b[0]=0;num(b,220,counts[i]);text(dc,xx+16,141,ww-32,42,b,fontBig,status_color(i),DT_LEFT);}
 int y=211,h=floorY()-y;panel(dc,x,y,w,h);
 text(dc,x+18,y+12,w-36,28,diagAdvice?L"Troubleshooting recommendations":L"Check results",fontMedium,TEXT,DT_LEFT);
 pair(b,220,L"Snapshot: ",diagnosticTime);text(dc,x+18,y+40,w-36,21,b,fontSmall,MUTED,DT_LEFT);
 int rowH=diagAdvice?74:41;tableVisible=max(1,(h-111)/rowH);
 diagOffset=min(diagOffset,max(0,checkCount-tableVisible));
 int rows=min(tableVisible,checkCount-diagOffset),yy=y+67;
 for(int i=0;i<rows;i++){Check*c=&checkList[diagOffset+i];
  if(diagAdvice){line(dc,x+18,yy,x+w-18,yy,LINE,1);dot(dc,x+18,yy+11,8,status_color(c->state));text(dc,x+34,yy+1,w-52,25,c->title,fontMedium,TEXT,DT_LEFT);wrap_text(dc,x+34,yy+30,w-52,42,c->advice,fontSmall,MUTED);}
  else check_row(dc,x,w,yy,c->title,c->state,c->detail);
  yy+=rowH;
 }
 b[0]=0;num(b,220,rows?diagOffset+1:0);append(b,220,L"–");num(b,220,diagOffset+rows);append(b,220,L" of ");num(b,220,checkCount);append(b,220,L"  •  Read-only checks");
 line(dc,x+18,y+h-39,x+w-18,y+h-39,LINE,1);text(dc,x+18,y+h-35,w-245,29,b,fontSmall,MUTED,DT_LEFT);
}
static int proc_compare(int a,int b){
 Proc*p=&processes[a],*q=&processes[b];
 if(procSort==1){if(p->cpu!=q->cpu)return p->cpu>q->cpu;}
 else{if(p->memOk!=q->memOk)return p->memOk>q->memOk;if(p->mem!=q->mem)return p->mem>q->mem;}
 return p->pid<q->pid;
}
static int proc_index[MAX_PROCS];static int processVisible;
static void process_page(PTR dc){
 page_title(dc,L"Processes",L"Find running applications and inspect their current resource usage");
 int count=0;
 for(int i=0;i<procCount;i++){W b[24]={0};num(b,24,processes[i].pid);if(contains(processes[i].name,processQuery)||contains(b,processQuery)){int j=count++;while(j>0&&proc_compare(i,proc_index[j-1])){proc_index[j]=proc_index[j-1];j--;}proc_index[j]=i;}}
 int x=mx(),w=mw(),y=157,h=floorY()-y;
 rounded(dc,x,106,max(120,w-345),36,7,CARD2,LINE);icon(dc,10,x+10,114,MUTED);
 panel(dc,x,y,w,h);
 int colPid=x+w*47/100,colCpu=x+w*62/100,colMem=x+w*80/100;
 text(dc,x+18,y+9,w*45/100,30,L"Process name",fontMedium,MUTED,DT_LEFT);
 text(dc,colPid,y+9,w*13/100,30,L"PID",fontSmall,MUTED,DT_LEFT);
 text(dc,colCpu,y+9,w*16/100,30,L"CPU share",fontSmall,MUTED,DT_LEFT);
 text(dc,colMem,y+9,w*18/100,30,L"Working set",fontSmall,MUTED,DT_LEFT);
 processVisible=max(1,(h-89)/33);
 if(procOffset>=count)procOffset=max(0,count-processVisible);
 if(procOffset>max(0,count-processVisible))procOffset=max(0,count-processVisible);
 W b[80];int rows=min(processVisible,count-procOffset);
 for(int i=0;i<rows;i++){
  Proc*p=&processes[proc_index[procOffset+i]];int yy=y+46+33*i;
  if(i%2)fill(dc,x+1,yy,w-2,33,CARD2);
  line(dc,x+17,yy,x+w-17,yy,LINE,1);
  text(dc,x+18,yy,w*45/100-15,33,p->name,fontNormal,TEXT,DT_LEFT);
  b[0]=0;num(b,80,p->pid);text(dc,colPid,yy,w*13/100,33,b,fontNormal,MUTED,DT_LEFT);
  pct(b,80,p->cpu);text(dc,colCpu,yy,w*16/100,33,b,fontNormal,p->cpu>25?WARN:TEXT,DT_LEFT);
  if(p->memOk)units(b,80,p->mem);else copy(b,80,L"Unavailable");
  text(dc,colMem,yy,w*18/100,33,b,fontNormal,TEXT,DT_LEFT);
 }
 if(!rows)text(dc,x+18,y+57,w-36,32,procScanned?L"No matching processes":L"Process inventory unavailable",fontNormal,MUTED,DT_LEFT);
 b[0]=0;num(b,80,(U64)count);append(b,80,L" matching  •  ");num(b,80,(U64)(rows?procOffset+1:0));append(b,80,L"–");num(b,80,(U64)(procOffset+rows));
 if(procTrunc)append(b,80,L"  •  capped");
 line(dc,x+18,y+h-37,x+w-18,y+h-37,LINE,1);
 text(dc,x+18,y+h-34,w-36,28,b,fontSmall,MUTED,DT_LEFT);
}
#include "advanced_ui.inc"
static void draw(PTR dc){
 fill(dc,0,0,clientW,clientH,BG);fill(dc,0,0,SIDE,clientH,SIDEBAR);line(dc,SIDE-1,0,SIDE-1,clientH,LINE,1);
 rounded(dc,20,24,42,42,11,TEAL,TEAL);icon(dc,2,31,35,NAVY);
 text(dc,72,21,132,29,L"PulsePC",fontTitle,TEXT,DT_LEFT);
 text(dc,73,51,130,21,L"Desktop monitor",fontSmall,MUTED,DT_LEFT);
 line(dc,19,89,SIDE-20,89,LINE,1);
 /* Sidebar nav buttons are real owner-drawn native controls. */
 int by=clientH-115;
 rounded(dc,15,by, SIDE-30,72,10,CARD,LINE);
 dot(dc,29,by+18,9,TEAL);text(dc,45,by+9,SIDE-64,26,L"Live monitoring",fontSmall,TEXT,DT_LEFT);
 text(dc,29,by+38,SIDE-58,22,L"Local • no uploads",fontSmall,MUTED,DT_LEFT);
 text(dc,21,clientH-34,SIDE-42,24,L"PulsePC v3.0",fontSmall,MUTED,DT_LEFT);
 if(page==0)overview(dc);else if(page==1)hardware(dc);else if(page==2)diagnostic(dc);else if(page==3)process_page(dc);else if(page==4)sensors_page(dc);else if(page==5)storage_page(dc);else if(page==6)drivers_page(dc);else services_page(dc);
 line(dc,mx(),clientH-29,clientW-PAD,clientH-29,LINE,1);
 text(dc,mx(),clientH-28,mw()/2,23,L"Armaan Khan • Portfolio project",fontSmall,MUTED,DT_LEFT);
 text(dc,mx()+mw()/2,clientH-28,mw()/2,23,L"Live metrics • every 2 seconds",fontSmall,MUTED,DT_RIGHT);
}
static void draw_button(const DRAWITEMSTRUCT*d){
 if(!d||d->type!=4)return;
 int id=(int)d->id,x=d->rect.left,y=d->rect.top,w=d->rect.right-x,h=d->rect.bottom-y;
 int pressed=(d->state&1)!=0,focused=(d->state&0x10)!=0;
 if((id>=100&&id<=103)||(id>=120&&id<=123)){
  const W*names[]={L"Overview",L"Hardware",L"Diagnostics",L"Processes",L"Sensors",L"Drive health",L"Drivers",L"Services"};
  const int icons[]={0,1,2,3,2,9,8,3};
  int index=id>=120?id-116:id-100;int active=page==index;
  fill(d->dc,x,y,w,h,SIDEBAR);
  U32 bg=active?DARKTEAL:pressed?CARD2:SIDEBAR,edge=focused?TEAL:bg;
  rounded(d->dc,x,y,w,h,9,bg,edge);
  if(active)rounded(d->dc,x+2,y+12,3,h-24,1,TEAL,TEAL);
  icon(d->dc,icons[index],x+13,y+(h-21)/2,active?TEAL:MUTED);
  text(d->dc,x+44,y,w-54,h,names[index],fontNormal,active?TEAL:TEXT,DT_LEFT);
 }else{
  const W*caption=id==104?L"Export PDF":id==105?L"Run checks":id==106?(procSort?L"Sort: CPU":L"Sort: memory"):id==107?L"Previous":id==108?L"Next":id==130?L"Refresh":id==131?(diagAdvice?L"View checks":L"Advice"):id==132?L"Stop selected":L"Start selected";
  int disabled=(d->state&4)!=0;int primary=id==105||id==133;
  U32 bg=primary?(pressed?RGB(50,185,153):TEAL):(pressed?CARD2:CARD);
  fill(d->dc,x,y,w,h,BG);
  if(disabled)bg=CARD;
  rounded(d->dc,x,y,w,h,8,bg,focused?TEAL:primary&&!disabled?TEAL:LINE);
  if(id==104){icon(d->dc,4,x+11,y+(h-21)/2,TEAL);text(d->dc,x+36,y,w-42,h,caption,fontNormal,TEXT,DT_LEFT);}
  else text(d->dc,x+6,y,w-12,h,caption,fontNormal,disabled?MUTED:id==132?RED:primary?NAVY:TEXT,DT_CENTER);
 }
}
static PTR create_button(const W*label,int id){
 PTR b=A.CreateWindowExW(0,L"BUTTON",label,WS_CHILD|WS_VISIBLE|WS_TABSTOP|0xBu,0,0,10,10,mainWindow,(PTR)(IPTR)id,instance,0);
 if(b)A.SendMessageW(b,0x30,(UPTR)fontNormal,1);
 return b;
}
static void update_service_buttons(void){
 int canStop=0,canStart=0;
 for(int i=0;i<serviceCount;i++)if(serviceSelected[0]&&same(services[i].name,serviceSelected)&&service_allowance(services[i].name)){canStop=services[i].state==4&&(services[i].controls&1);canStart=services[i].state==1;break;}
 A.EnableWindow(btnStop,canStop);A.EnableWindow(btnStart,canStart);
}
static void layout(void){
 for(int i=0;i<8;i++){PTR b=i<4?buttons[i]:extraNav[i-4];A.MoveWindow(b,14,102+i*46,SIDE-28,40,1);A.InvalidateRect(b,0,0);}
 A.MoveWindow(buttons[4],clientW-PAD-151,30,151,40,1);
 A.MoveWindow(buttons[5],clientW-PAD-275,30,112,40,1);A.ShowWindow(buttons[5],page==2?5:0);
 A.MoveWindow(btnAdvice,clientW-PAD-420,30,136,40,1);A.ShowWindow(btnAdvice,page==2?5:0);
 A.MoveWindow(btnRefresh,clientW-PAD-262,30,98,40,1);A.ShowWindow(btnRefresh,page>=4?5:0);
 int x=mx(),w=mw(),tablePage=page==3||page==6||page==7;
 A.MoveWindow(searchBox,x+36,114,max(80,w-390),21,1);A.ShowWindow(searchBox,tablePage?5:0);
 A.MoveWindow(buttons[6],x+w-333,106,126,36,1);A.ShowWindow(buttons[6],page==3?5:0);
 int bottom=page==2||page==5;
 A.MoveWindow(buttons[7],x+w-198,bottom?floorY()-35:106,94,bottom?29:36,1);
 A.MoveWindow(buttons[8],x+w-95,bottom?floorY()-35:106,95,bottom?29:36,1);
 A.ShowWindow(buttons[7],tablePage||bottom?5:0);A.ShowWindow(buttons[8],tablePage||bottom?5:0);
 A.MoveWindow(btnStop,x+w-260,floorY()-55,122,37,1);A.ShowWindow(btnStop,page==7?5:0);
 A.MoveWindow(btnStart,x+w-126,floorY()-55,126,37,1);A.ShowWindow(btnStart,page==7?5:0);
 if(page==7)update_service_buttons();
}
static void activate_page(int desired){
 page=desired;
 if(page==2)run_checks();
 if(page==7)refresh_services();
 if(page==3||page==6||page==7){
  W*q=page==3?processQuery:page==6?driverQuery:serviceQuery;
  A.SendMessageW(searchBox,0xC,0,(IPTR)q);
  A.SendMessageW(searchBox,0x1501,0,(IPTR)(page==3?L"Search process or PID":page==6?L"Search driver name or class":L"Search service name or display name"));
 }
 layout();
}
static void jump_page(int direction){
 int *off=page==2?&diagOffset:page==3?&procOffset:page==5?&storageOffset:page==6?&driverOffset:page==7?&serviceOffset:0;
 if(off)*off=max(0,*off+direction*(page==3?max(1,processVisible):max(1,tableVisible)));
}
static PTR make_font(int size,int weight){return A.CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,5,0,L"Segoe UI");}
static IPTR WIN wndproc(PTR hwnd,U32 msg,UPTR wp,IPTR lp){
 switch(msg){
 case WM_CREATE:{
  mainWindow=hwnd;
  int on=1;if(A.DwmSetWindowAttribute(hwnd,20,&on,sizeof(on))<0)A.DwmSetWindowAttribute(hwnd,19,&on,sizeof(on));
  fontSmall=make_font(13,400);fontNormal=make_font(15,400);fontMedium=make_font(17,600);fontTitle=make_font(24,650);fontBig=make_font(37,700);fontHero=make_font(31,650);
  editBrush=A.CreateSolidBrush(CARD2);
  buttons[0]=create_button(L"Overview",100);buttons[1]=create_button(L"Hardware",101);buttons[2]=create_button(L"Diagnostics",102);buttons[3]=create_button(L"Processes",103);buttons[4]=create_button(L"Export report",104);
  extraNav[0]=create_button(L"Sensors",120);extraNav[1]=create_button(L"Drive health",121);extraNav[2]=create_button(L"Drivers",122);extraNav[3]=create_button(L"Services",123);btnRefresh=create_button(L"Refresh",130);btnAdvice=create_button(L"Advice",131);btnStop=create_button(L"Stop selected",132);btnStart=create_button(L"Start selected",133);
  buttons[5]=create_button(L"Run checks",105);buttons[6]=create_button(L"Sort: memory",106);buttons[7]=create_button(L"Previous",107);buttons[8]=create_button(L"Next",108);
  searchBox=A.CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_TABSTOP|0x80,24,218,280,21,hwnd,(PTR)(IPTR)110,instance,0);
  A.SendMessageW(searchBox,0x30,(UPTR)fontNormal,1);A.SendMessageW(searchBox,0x1501,0,(IPTR)L"Search process or PID");A.SendMessageW(searchBox,0xC5,79,0);A.SendMessageW(searchBox,0xD3,3,(IPTR)((1u<<16)|1u));
  collect_hardware();sample();layout();A.SetTimer(hwnd,1,2000,0);return 0;}
 case WM_DRAWITEM:draw_button((const DRAWITEMSTRUCT*)lp);return 1;
 case WM_CTLCOLOREDIT:case WM_CTLCOLORSTATIC:
  if((PTR)lp==searchBox){A.SetBkColor((PTR)wp,CARD2);A.SetTextColor((PTR)wp,TEXT);return (IPTR)editBrush;}
  return A.DefWindowProcW(hwnd,msg,wp,lp);
 case WM_SIZE:{RECT r;A.GetClientRect(hwnd,&r);clientW=r.right;clientH=r.bottom;if(clientW>0&&clientH>0){layout();A.InvalidateRect(hwnd,0,0);}return 0;}
 case WM_GETMINMAXINFO:{MINMAXINFO*m=(MINMAXINFO*)lp;m->minTrack.x=1000;m->minTrack.y=730;return 0;}
 case WM_ERASEBKGND:return 1;
 case WM_TIMER:if(wp==1){sample();if(page==7){refresh_services();update_service_buttons();}A.InvalidateRect(hwnd,0,0);}return 0;
 case WM_MOUSEWHEEL:{int d=(int)(int16_t)(wp>>16);jump_page(d>0?-1:1);A.InvalidateRect(hwnd,0,0);return 0;}
 case 0x201:if(page==7){int x=(int)(int16_t)(lp&0xffff),y=(int)(int16_t)((UPTR)lp>>16);select_service_row(x,y);update_service_buttons();A.InvalidateRect(hwnd,0,0);}return 0;
 case WM_COMMAND:{
  int id=(int)(wp&0xffff),note=(int)((wp>>16)&0xffff);
  if(id==110&&note==0x300){
   if(page==3){A.GetWindowTextW(searchBox,processQuery,80);procOffset=0;}
   else if(page==6){A.GetWindowTextW(searchBox,driverQuery,80);driverOffset=0;}
   else if(page==7){A.GetWindowTextW(searchBox,serviceQuery,80);serviceOffset=0;serviceSelected[0]=0;update_service_buttons();}
  }
  else if(note==0){
   if(id>=100&&id<=103)activate_page(id-100);
   else if(id>=120&&id<=123)activate_page(id-116);
   else if(id==104)export_report();
   else if(id==105)run_checks();
   else if(id==106){procSort^=1;procOffset=0;A.SendMessageW(buttons[6],0xC,0,(IPTR)(procSort?L"Sort: CPU":L"Sort: memory"));A.InvalidateRect(buttons[6],0,0);}
   else if(id==107)jump_page(-1);
   else if(id==108)jump_page(1);
   else if(id==130){if(page==7){refresh_services();update_service_buttons();}else{inventoryRequested=1;if(!nvReady)nvAttempted=0;sample_gpu();collector_tick();}}
   else if(id==131){diagAdvice^=1;diagOffset=0;A.SendMessageW(btnAdvice,0xC,0,(IPTR)(diagAdvice?L"View checks":L"Advice"));A.InvalidateRect(btnAdvice,0,0);}
   else if(id==132){service_action(0);update_service_buttons();}
   else if(id==133){service_action(1);update_service_buttons();}
  }
  A.InvalidateRect(hwnd,0,0);return 0;}
 case WM_PAINT:{
  PAINTSTRUCT ps;PTR dc=A.BeginPaint(hwnd,&ps);
  if(dc&&clientW>0&&clientH>0){PTR mem=A.CreateCompatibleDC(dc),bmp=A.CreateCompatibleBitmap(dc,clientW,clientH);
   if(mem&&bmp){PTR old=A.SelectObject(mem,bmp);draw(mem);A.BitBlt(dc,0,0,clientW,clientH,mem,0,0,0x00CC0020);A.SelectObject(mem,old);}
   else draw(dc);
   if(bmp)A.DeleteObject(bmp);
   if(mem)A.DeleteDC(mem);
  }
  A.EndPaint(hwnd,&ps);return 0;}
 case WM_DESTROY:
  A.KillTimer(hwnd,1);cleanup_advanced();if(fontSmall)A.DeleteObject(fontSmall);if(fontNormal)A.DeleteObject(fontNormal);if(fontMedium)A.DeleteObject(fontMedium);if(fontTitle)A.DeleteObject(fontTitle);if(fontBig)A.DeleteObject(fontBig);if(fontHero)A.DeleteObject(fontHero);if(editBrush)A.DeleteObject(editBrush);A.PostQuitMessage(0);return 0;
 default:return A.DefWindowProcW(hwnd,msg,wp,lp);
 }
}
void WIN entry(void){
 instance=A.GetModuleHandleW(0);WNDCLASSEXW wc={0};wc.size=sizeof(wc);wc.proc=wndproc;wc.instance=instance;wc.name=L"PulsePCNativeWindow";wc.cursor=A.LoadCursorW(0,(const W*)(UPTR)32512);wc.icon=A.LoadIconW(0,(const W*)(UPTR)32512);wc.smallIcon=wc.icon;
 if(!A.RegisterClassExW(&wc)){A.MessageBoxW(0,L"PulsePC could not register its window.",L"PulsePC",0x10);A.ExitProcess(1);}
 PTR hwnd=A.CreateWindowExW(0,wc.name,L"PulsePC Desktop — PC Health & Diagnostics",WS_OVERLAPPEDWINDOW|0x02000000u,(int)0x80000000u,(int)0x80000000u,1250,820,0,0,instance,0);
 if(!hwnd){A.MessageBoxW(0,L"PulsePC could not open its window.",L"PulsePC",0x10);A.ExitProcess(1);}
 A.ShowWindow(hwnd,5);A.UpdateWindow(hwnd);MSG msg;BOOL result;while((result=A.GetMessageW(&msg,0,0,0))>0){A.TranslateMessage(&msg);A.DispatchMessageW(&msg);}A.ExitProcess(result<0?1:0);
}
static void (WIN *const image_relocation_anchor)(void) __attribute__((used))=entry;
