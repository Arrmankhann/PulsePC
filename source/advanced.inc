/* Read-only NVIDIA NVML, asynchronous Windows inventory, and guarded SCM control. */
#define UNKNOWN_U64 ((U64)-1)
#define MAX_PHYSICAL 24
#define MAX_DRIVERS 160
#define MAX_SERVICES 768
static int same(const W*a,const W*b){while(*a&&*b&&lower(*a)==lower(*b)){a++;b++;}return !*a&&!*b;}
static int numeric(const W*s){if(!*s)return -1;int n=0;while(*s){if(*s<L'0'||*s>L'9'||n>100000000)return -1;n=n*10+*s++-L'0';}return n;}
static U64 numeric64(const W*s){if(!*s)return UNKNOWN_U64;U64 n=0;while(*s){if(*s<L'0'||*s>L'9'||n>1844674407370955160ULL||(n==1844674407370955160ULL&&*s>L'5'))return UNKNOWN_U64;n=n*10+*s++-L'0';}return n;}
static void uint_label(W*d,int cap,U64 n,const W*suffix){d[0]=0;if(n==UNKNOWN_U64){copy(d,cap,L"Unavailable");return;}num(d,cap,n);append(d,cap,suffix);}
static void temp_label(W*d,int cap,int n){uint_label(d,cap,n<0?UNKNOWN_U64:(U64)n,L" °C");}
static int thermal_value(int n){return n>=0&&n<=150?n:-1;}
static int usage_value(int n){return n>=0&&n<=100?n:-1;}

typedef struct {U32 gpu,memory;} NVUtil;
typedef struct {U64 total,free,used;} NVMem;
typedef int (WIN *NVInit)(void);
typedef int (WIN *NVCount)(U32*);
typedef int (WIN *NVHandle)(U32,PTR*);
typedef int (WIN *NVName)(PTR,char*,U32);
typedef int (WIN *NVTemp)(PTR,U32,U32*);
typedef int (WIN *NVUse)(PTR,NVUtil*);
typedef int (WIN *NVMemFn)(PTR,NVMem*);
typedef int (WIN *NVVersion)(char*,U32);
static PTR nvlib,nvdev;
static NVInit nvShutdown;
static NVName nvName;static NVTemp nvTemp;static NVUse nvUse;static NVMemFn nvMemory;
static W nvGpuName[160],nvDriver[80];
static int nvReady,nvAttempted,gpuUtil=-1,gpuTemp=-1,gpuMemPct=-1;
static U64 gpuMemUsed=UNKNOWN_U64,gpuMemTotal=UNKNOWN_U64;
static void init_gpu(void){
 if(nvAttempted)return;
 nvAttempted=1;
 W path[520];U32 n=A.GetSystemDirectoryW(path,520);
 if(n&&n<500){append(path,520,L"\\nvml.dll");nvlib=A.LoadLibraryExW(path,0,0x900);}
 if(!nvlib){
  U32 size=sizeof(path);path[0]=0;
  if(A.RegGetValueW(HKEY_LOCAL_MACHINE,L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion",L"ProgramFilesDir",2,0,path,&size)==0&&path[0]){
   path[519]=0;append(path,520,L"\\NVIDIA Corporation\\NVSMI\\nvml.dll");nvlib=A.LoadLibraryExW(path,0,0x900);
  }
 }
 if(!nvlib)return;
 NVInit init=(NVInit)A.GetProcAddress(nvlib,"nvmlInit_v2");
 nvShutdown=(NVInit)A.GetProcAddress(nvlib,"nvmlShutdown");
 NVCount count=(NVCount)A.GetProcAddress(nvlib,"nvmlDeviceGetCount_v2");
 NVHandle get=(NVHandle)A.GetProcAddress(nvlib,"nvmlDeviceGetHandleByIndex_v2");
 nvName=(NVName)A.GetProcAddress(nvlib,"nvmlDeviceGetName");nvTemp=(NVTemp)A.GetProcAddress(nvlib,"nvmlDeviceGetTemperature");
 nvUse=(NVUse)A.GetProcAddress(nvlib,"nvmlDeviceGetUtilizationRates");nvMemory=(NVMemFn)A.GetProcAddress(nvlib,"nvmlDeviceGetMemoryInfo");
 NVVersion driver=(NVVersion)A.GetProcAddress(nvlib,"nvmlSystemGetDriverVersion");
 U32 devices=0;
 if(!init||!nvShutdown||!count||!get||init()!=0)goto failed;
 if(count(&devices)!=0||!devices||get(0,&nvdev)!=0){nvShutdown();goto failed;}
 nvReady=1;char b[160]={0};
 if(nvName&&nvName(nvdev,b,sizeof(b))==0)A.MultiByteToWideChar(65001,0,b,-1,nvGpuName,160);
 if(driver){memset(b,0,sizeof(b));if(driver(b,sizeof(b))==0)A.MultiByteToWideChar(65001,0,b,-1,nvDriver,80);}
 return;
failed:A.FreeLibrary(nvlib);nvlib=0;nvdev=0;
}
static void sample_gpu(void){
 init_gpu();gpuUtil=gpuTemp=gpuMemPct=-1;gpuMemUsed=gpuMemTotal=UNKNOWN_U64;
 if(!nvReady)return;
 NVUtil u={0};NVMem m={0};U32 t=0;
 if(nvUse&&nvUse(nvdev,&u)==0)gpuUtil=usage_value((int)u.gpu);
 if(nvTemp&&nvTemp(nvdev,0,&t)==0)gpuTemp=thermal_value((int)t);
 if(nvMemory&&nvMemory(nvdev,&m)==0&&m.total&&m.used<=m.total){gpuMemTotal=m.total;gpuMemUsed=m.used;gpuMemPct=(int)(m.used*100/m.total);}
}
typedef struct {W name[150],health[50],media[25];U64 size,hours,readErrors,writeErrors;int temp,wear;} Physical;
typedef struct {W name[150],className[40],version[60],date[24];} DriverInfo;
static Physical physical[MAX_PHYSICAL];
static DriverInfo driverList[MAX_DRIVERS];
static int physicalCount,driverCount,smartCount=-1,smartWarnings=-1,cpuTemp=-1,zoneTemp=-1;
static W cpuSensor[120],collectorMessage[160]=L"Waiting for Windows inventory";
static int inventoryReady,thermalReady,inventoryRequested=1,collectorMode;
static U64 lastInventory,lastThermal,collectorStarted;
static PTR childProcess,pipeRead;
static char collectorBytes[131072];static W collectorWide[131072],cmdline[12000];
static U32 gotBytes;
static int collectorOverflow;
static const W scriptPrefix[]=
 L"$ErrorActionPreference='SilentlyContinue';$ProgressPreference='SilentlyContinue';[Console]::OutputEncoding=[Text.UTF8Encoding]::new($false);"
 L"function Q($x){if($null -eq $x){return ''};return (([string]($x -join ', ')).Replace('|',' ').Replace([char]13,' ').Replace([char]10,' '))};"
 L"function Emit($a){$s='';for($i=0;$i -lt $a.Count;$i++){if($i -gt 0){$s+='|'};$s+=(Q $a[$i])};[Console]::WriteLine($s)};"
 L"$t=$null;foreach($ns in @('root/LibreHardwareMonitor','root/OpenHardwareMonitor')){"
 L"$t=Get-CimInstance -Namespace $ns -ClassName Sensor -ErrorAction SilentlyContinue | Where-Object {$_.SensorType -eq 'Temperature' -and $_.Name -match 'CPU Package|Tctl|Tdie|CPU Die|Core Average'} | Sort-Object Value -Descending | Select-Object -First 1;"
 L"if($null -ne $t){Emit @('T',[math]::Round($t.Value),$t.Name);break}};"
 L"$z=Get-CimInstance -Namespace 'root/wmi' -ClassName MSAcpi_ThermalZoneTemperature -ErrorAction SilentlyContinue | Select-Object -First 1;"
 L"if($null -ne $z -and $z.CurrentTemperature -gt 0){Emit @('Z',[math]::Round(($z.CurrentTemperature/10)-273.15))};"
 L"Emit @('THERMALDONE');";
static const W scriptInventory[]=
 L"$drives=@(Get-PhysicalDisk -ErrorAction SilentlyContinue | Select-Object -First 24);foreach($d in $drives){"
 L"$r=Get-StorageReliabilityCounter -PhysicalDisk $d -ErrorAction SilentlyContinue | Select-Object -First 1;"
 L"Emit @('D',$d.FriendlyName,$d.HealthStatus,$d.MediaType,$d.Size,$r.Temperature,$r.Wear,$r.PowerOnHours,$r.ReadErrorsTotal,$r.WriteErrorsTotal)};"
 L"$sm=@(Get-CimInstance -Namespace 'root/wmi' -ClassName MSStorageDriver_FailurePredictStatus -ErrorAction SilentlyContinue | Where-Object {$null -ne $_.PredictFailure});"
 L"if($sm.Count -gt 0){$warnings=@($sm | Where-Object {$_.PredictFailure -eq $true}).Count;Emit @('S',$sm.Count,$warnings)};"
 L"$drivers=Get-CimInstance Win32_PnPSignedDriver -ErrorAction SilentlyContinue | Where-Object {$_.DeviceName -and $_.DeviceClass -in @('DISPLAY','NET','MEDIA','HDC','SCSIADAPTER','DISKDRIVE','SYSTEM','USB')} | Sort-Object DeviceClass,DeviceName | Select-Object -First 160;"
 L"foreach($d in $drivers){$dt='';if($d.DriverDate){try{$dt=$d.DriverDate.ToString('yyyy-MM-dd')}catch{}};Emit @('R',$d.DeviceName,$d.DeviceClass,$d.DriverVersion,$dt)};Emit @('INVENTORYDONE');";
static int split_fields(W*line,W**fields,int cap){
 int n=1;fields[0]=line;for(W*p=line;*p;p++)if(*p==L'|'){*p=0;if(n>=cap)break;fields[n++]=p+1;}return n;
}
static void parse_collector(W*buf,int mode){
 int newThermal=0,newInventory=0;int ctemp=-1,ztemp=-1;W sensor[120]={0};
 if(contains(buf,L"INVENTORYDONE")&&mode==2){physicalCount=0;driverCount=0;smartCount=smartWarnings=-1;newInventory=1;}
 for(W*p=buf;*p;){
  W*q=p;while(*q&&*q!=L'\n'&&*q!=L'\r')q++;W *next=q;while(*next==L'\n'||*next==L'\r')next++;
  *q=0;W*f[12];int n=split_fields(p,f,12);
  if(same(f[0],L"THERMALDONE"))newThermal=1;
  else if(n>=3&&same(f[0],L"T")){ctemp=thermal_value(numeric(f[1]));copy(sensor,120,f[2]);}
  else if(n>=2&&same(f[0],L"Z"))ztemp=thermal_value(numeric(f[1]));
  else if(newInventory&&n>=10&&same(f[0],L"D")&&physicalCount<MAX_PHYSICAL){
   Physical*d=&physical[physicalCount++];copy(d->name,150,f[1]);copy(d->health,50,f[2]);copy(d->media,25,f[3]);d->size=numeric64(f[4]);d->temp=thermal_value(numeric(f[5]));d->wear=usage_value(numeric(f[6]));d->hours=numeric64(f[7]);d->readErrors=numeric64(f[8]);d->writeErrors=numeric64(f[9]);
  }else if(newInventory&&n>=3&&same(f[0],L"S")){smartCount=numeric(f[1]);smartWarnings=numeric(f[2]);if(smartWarnings<0||smartWarnings>smartCount)smartCount=smartWarnings=-1;}
  else if(newInventory&&n>=5&&same(f[0],L"R")&&driverCount<MAX_DRIVERS){DriverInfo*d=&driverList[driverCount++];copy(d->name,150,f[1]);copy(d->className,40,f[2]);copy(d->version,60,f[3]);copy(d->date,24,f[4]);}
  p=next;
 }
 if(newThermal){cpuTemp=ctemp;zoneTemp=ztemp;copy(cpuSensor,120,sensor);thermalReady=1;}
 if(newInventory){inventoryReady=1;copy(collectorMessage,160,L"Windows inventory collected • refresh for updated drive data");}
 else if(mode==2){inventoryReady=0;physicalCount=driverCount=0;smartCount=smartWarnings=-1;copy(collectorMessage,160,L"Windows inventory unavailable or incomplete • select Refresh");}
}
static int start_collector(int mode){
 W exe[520];U32 n=A.GetSystemDirectoryW(exe,520);if(!n||n>=450)return 0;
 append(exe,520,L"\\WindowsPowerShell\\v1.0\\powershell.exe");
 cmdline[0]=0;append(cmdline,12000,L"\"");append(cmdline,12000,exe);append(cmdline,12000,L"\" -NoLogo -NoProfile -NonInteractive -Command \"");append(cmdline,12000,scriptPrefix);if(mode==2)append(cmdline,12000,scriptInventory);append(cmdline,12000,L"\"");
 SECURITY_ATTRIBUTES sa={sizeof(sa),0,1};PTR rd=0,wr=0;
 if(!A.CreatePipe(&rd,&wr,&sa,0))return 0;
 if(!A.SetHandleInformation(rd,1,0)){A.CloseHandle(rd);A.CloseHandle(wr);return 0;}
 PTR nul=A.CreateFileW(L"NUL",0x80000000u,3,&sa,3,0x80,0);
 if(nul==INVALID_HANDLE||!nul){A.CloseHandle(rd);A.CloseHandle(wr);return 0;}
 STARTUPINFOW si={0};si.cb=sizeof(si);si.flags=0x100;si.stdIn=nul;si.stdOut=wr;si.stdErr=wr;
 PROCESS_INFORMATION pi={0};
 BOOL ok=A.CreateProcessW(exe,cmdline,0,0,1,0x08000000u,0,0,&si,&pi);
 A.CloseHandle(wr);A.CloseHandle(nul);
 if(!ok){A.CloseHandle(rd);return 0;}
 A.CloseHandle(pi.thread);childProcess=pi.process;pipeRead=rd;gotBytes=0;collectorOverflow=0;collectorMode=mode;collectorStarted=A.GetTickCount64();
 if(mode==2)copy(collectorMessage,160,L"Collecting Windows drive health and driver inventory…");
 return 1;
}
static void drain_collector(void){
 U32 avail=0;
 while(pipeRead&&A.PeekNamedPipe(pipeRead,0,0,0,&avail,0)&&avail){
  char garbage[1024];U32 read=0,space=(U32)sizeof(collectorBytes)-gotBytes-1;
  if(!space){collectorOverflow=1;if(!A.ReadFile(pipeRead,garbage,min((int)avail,1024),&read,0)||!read)break;}
  else {if(!A.ReadFile(pipeRead,collectorBytes+gotBytes,min((int)avail,(int)space),&read,0)||!read)break;gotBytes+=read;}
 }
}
static void collector_tick(void){
 U64 now=A.GetTickCount64();
 if(childProcess){
  drain_collector();U32 wait=A.WaitForSingleObject(childProcess,0);int timeout=now-collectorStarted>60000;
  if(wait==0||timeout||wait==0xffffffffu){
   if(timeout||wait==0xffffffffu)A.TerminateProcess(childProcess,1);
   drain_collector();collectorBytes[gotBytes]=0;
   U32 code=1;if(wait==0)A.GetExitCodeProcess(childProcess,&code);
   int chars=0;if(!collectorOverflow&&!timeout&&code==0&&gotBytes)chars=A.MultiByteToWideChar(65001,0,collectorBytes,(int)gotBytes,collectorWide,131071);
   if(chars>0){collectorWide[chars]=0;parse_collector(collectorWide,collectorMode);}else {cpuTemp=zoneTemp=-1;cpuSensor[0]=0;thermalReady=0;if(collectorMode==2){physicalCount=driverCount=0;smartCount=smartWarnings=-1;inventoryReady=0;copy(collectorMessage,160,L"Windows inventory unavailable • select Refresh to try again");}}
   if(collectorMode==2)lastInventory=now;
   lastThermal=now;A.CloseHandle(childProcess);A.CloseHandle(pipeRead);childProcess=pipeRead=0;
  }
 }
 if(!childProcess){
  if(inventoryRequested||!lastInventory||now-lastInventory>120000){inventoryRequested=0;if(!start_collector(2)){lastInventory=lastThermal=now;copy(collectorMessage,160,L"Windows inventory could not start • select Refresh");}}
  else if(!lastThermal||now-lastThermal>12000){if(!start_collector(1))lastThermal=now;}
 }
}
static void cleanup_advanced(void){if(childProcess){A.TerminateProcess(childProcess,1);A.CloseHandle(childProcess);A.CloseHandle(pipeRead);childProcess=pipeRead=0;}if(nvReady&&nvShutdown)nvShutdown();if(nvlib)A.FreeLibrary(nvlib);}

typedef struct {W name[180],display[180];U32 state,controls,pid;} Service;
static Service services[MAX_SERVICES];static unsigned char serviceBuffer[262144] __attribute__((aligned(8)));
static int serviceCount,serviceReady,serviceCapped,serviceOffset,driverOffset,storageOffset,tableVisible;
static W serviceSelected[180],serviceQuery[80],driverQuery[80],serviceMessage[160]=L"Select a service to view available actions";
static const W *service_allowance(const W*name){
 if(same(name,L"Spooler"))return L"Printing will stop until this service starts again.";
 if(same(name,L"WSearch"))return L"Windows search indexing will pause; search may become slower.";
 if(same(name,L"SysMain"))return L"Windows application preloading will pause.";
 if(same(name,L"Fax"))return L"Fax functionality will be interrupted.";
 if(same(name,L"MapsBroker"))return L"Offline maps operations may be interrupted.";
 if(same(name,L"XboxGipSvc")||same(name,L"XblAuthManager")||same(name,L"XblGameSave")||same(name,L"XboxNetApiSvc"))return L"Xbox accessories, sign-in, game saves or online features may be interrupted.";
 if(same(name,L"WMPNetworkSvc"))return L"Media sharing will be interrupted.";
 return 0;
}
static const W* service_state(U32 state){return state==1?L"Stopped":state==4?L"Running":state==2?L"Starting":state==3?L"Stopping":state==7?L"Paused":L"Transition";}
static void refresh_services(void){
 serviceReady=0;serviceCount=0;serviceCapped=0;
 PTR manager=A.OpenSCManagerW(0,0,5);if(!manager){copy(serviceMessage,160,L"Unable to enumerate services with current permissions");return;}
 U32 resume=0,needed=0,count=0;int calls=0;
 do{
  BOOL ok=A.EnumServicesStatusExW(manager,0,0x30,3,serviceBuffer,sizeof(serviceBuffer),&needed,&count,&resume,0);
  U32 error=ok?0:A.GetLastError();
  if(!ok&&error!=234)break;
  serviceReady=1;ENUM_SERVICE_STATUS_PROCESSW*rows=(ENUM_SERVICE_STATUS_PROCESSW*)serviceBuffer;
  if((U64)count*sizeof(*rows)>sizeof(serviceBuffer))break;
  for(U32 i=0;i<count;i++){
   if(serviceCount>=MAX_SERVICES){serviceCapped=1;break;}
   Service*s=&services[serviceCount++];copy(s->name,180,rows[i].name);copy(s->display,180,rows[i].display);s->state=rows[i].status.state;s->controls=rows[i].status.controls;s->pid=rows[i].status.pid;
  }
  if(ok||!resume||serviceCapped)break;
 }while(++calls<5);
 A.CloseServiceHandle(manager);
 if(!serviceReady)copy(serviceMessage,160,L"Windows service list unavailable");
}
static void service_action(int start){
 const W*impact=service_allowance(serviceSelected);
 if(!impact){A.MessageBoxW(mainWindow,L"PulsePC only changes a limited set of optional services. Critical, security and unsupported services are protected.",L"Service protected",0x30);return;}
 W message[400];copy(message,400,start?L"Start ":L"Stop ");append(message,400,serviceSelected);append(message,400,L"?\r\n\r\n");append(message,400,start?L"The service's startup type will not be changed.":impact);append(message,400,L"\r\n\r\nContinue?");
 if(A.MessageBoxW(mainWindow,message,L"Confirm Windows service action",0x24|0x100)!=6)return; /* Yes, with No as default */
 PTR manager=A.OpenSCManagerW(0,0,1);if(!manager){copy(serviceMessage,160,L"Service Control Manager access denied");return;}
 PTR h=A.OpenServiceW(manager,serviceSelected,start?0x14:0x2c);if(!h){copy(serviceMessage,160,L"Access denied or service unavailable. No service was changed.");A.CloseServiceHandle(manager);return;}
 SERVICE_STATUS_PROCESS st={0};U32 bytes=0;
 if(!A.QueryServiceStatusEx(h,0,&st,sizeof(st),&bytes)){copy(serviceMessage,160,L"Unable to verify current service state");goto done;}
 if(start){
  if(st.state!=1){copy(serviceMessage,160,L"Only a stopped optional service can be started");goto done;}
  copy(serviceMessage,160,A.StartServiceW(h,0,0)?L"Start requested • refresh to confirm final state":L"Start failed; check permission and service dependencies");
 }else{
  if(st.state!=4||!(st.controls&1)){copy(serviceMessage,160,L"Selected service is not running or does not accept STOP");goto done;}
  U32 needed=0,dependents=0;
  BOOL ok=A.EnumDependentServicesW(h,1,0,0,&needed,&dependents);
  if(!ok||needed||dependents){copy(serviceMessage,160,L"Stop blocked: active dependencies exist or could not be verified");goto done;}
  SERVICE_STATUS returned={0};copy(serviceMessage,160,A.ControlService(h,1,&returned)?L"Stop requested • refresh to confirm final state":L"Stop failed; check current permission or service state");
 }
done:A.CloseServiceHandle(h);A.CloseServiceHandle(manager);refresh_services();
}
typedef struct {W title[120],detail[160],advice[280];int state;} Check;
static Check checkList[64];static int checkCount,diagAdvice,diagOffset;
static void add_check(const W*title,const W*detail,int state,const W*advice){
 if(checkCount>=64)return;
 Check*c=&checkList[checkCount++];copy(c->title,120,title);copy(c->detail,160,detail);copy(c->advice,280,advice);c->state=state;
}
static int physical_status(const W*s){if(same(s,L"Healthy"))return 0;if(same(s,L"Warning"))return 1;if(same(s,L"Unhealthy"))return 2;return 3;}
static void snapshot_checks(void){
 W b[160],t[120];checkCount=0;diagOffset=0;
 pct(b,160,cpuPct);add_check(L"CPU utilization",b,status(cpuPct,85,95),cpuPct>=85?L"If CPU stays high when idle, open Processes and inspect the highest CPU users. High load during gaming is normal.":L"CPU use is a snapshot; check sustained readings under your normal workload.");
 pct(b,160,ramPct);add_check(L"Memory usage",b,status(ramPct,80,90),ramPct>=80?L"Close unused apps if RAM remains near capacity. Check the Processes page before considering a memory upgrade.":L"Monitor available memory when running your usual applications.");
 temp_label(b,160,cpuTemp);add_check(L"CPU temperature",b,status(cpuTemp,80,90),cpuTemp<0?L"CPU package sensor not exposed. An optional LibreHardwareMonitor or OpenHardwareMonitor WMI provider can supply it.":cpuTemp>=80?L"Check cooling under sustained load: fan operation, dust and airflow. Compare with your CPU manufacturer's thermal limits.":L"Sensor reading is workload-dependent; check sustained temperatures rather than one sample.");
 temp_label(b,160,gpuTemp);add_check(L"GPU temperature",b,status(gpuTemp,80,90),gpuTemp<0?L"NVIDIA temperature not available. Check that a supported NVIDIA driver is installed.":gpuTemp>=80?L"Monitor sustained GPU temperature and fan operation; compare with the GPU's specified operating limits.":L"GPU temperature is a point-in-time driver reading.");
 pct(b,160,gpuMemPct);add_check(L"GPU VRAM utilization",b,status(gpuMemPct,85,95),gpuMemPct>=85?L"High VRAM use can cause stutter. Lower texture settings or close GPU-intensive applications if needed.":L"VRAM use depends on workload; Windows may reserve device memory.");
 pct(b,160,gpuUtil);add_check(L"GPU utilization",b,gpuUtil<0?3:0,L"High GPU utilization is expected during graphics-heavy work. It does not indicate a hardware fault by itself.");
 if(adapterCount<0)copy(b,160,L"Unavailable");else uint_label(b,160,adapterCount,L" active");
 add_check(L"Network interfaces",b,adapterCount<0?3:adapterCount?0:1,L"An active adapter does not prove internet access. Check cable or Wi-Fi connection if connectivity fails.");
 for(int i=0;i<driveCount;i++){pair(t,120,L"Volume ",drives[i].root);pct(b,160,drives[i].pct);append(b,160,L" used");add_check(t,b,status(drives[i].pct,85,95),drives[i].pct>=85?L"Review large files and free space before installing updates or applications. Back up important files.":L"Capacity is not physical drive health.");}
 if(!driveCount)add_check(L"Disk capacity",L"Unavailable",3,L"Check volume availability in Windows.");
 if(smartCount>0){uint_label(b,160,(U64)smartWarnings,L" warning(s) across ");num(b,160,(U64)smartCount);append(b,160,L" reported");}
 else copy(b,160,L"Not reported");
 add_check(L"SMART prediction",b,smartCount<=0?3:smartWarnings>0?2:0,smartWarnings>0?L"Back up important data promptly and use the manufacturer's drive diagnostic tool.":L"A missing or negative SMART prediction is not a guarantee of drive reliability.");
 for(int i=0;i<physicalCount;i++){pair(t,120,L"Drive: ",physical[i].name);int st=physical_status(physical[i].health);add_check(t,physical[i].health[0]?physical[i].health:L"Unavailable",st,st==1||st==2?L"Back up important data and verify the Windows storage warning using the manufacturer's diagnostic software.":L"Windows storage-provider status is not a complete SMART or surface test.");}
 if(!physicalCount)add_check(L"Physical drive health",L"Unavailable",3,L"Windows storage providers may omit devices or counters; use the manufacturer's tool if you need a full diagnostic.");
}
