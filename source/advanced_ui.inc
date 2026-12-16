/* Advanced pages use the same native dark theme and owner-drawn controls. */
static void healthy_badge(PTR dc,int x,int y,int w,int st,const W*s){
 U32 color=status_color(st),bg=st==0?DARKTEAL:st==1?RGB(66,48,29):st==2?RGB(65,34,47):CARD2;
 rounded(dc,x,y,w,24,9,bg,bg);text(dc,x+5,y,w-10,24,s,fontSmall,color,DT_CENTER);
}
static void sensor_metric(PTR dc,int x,int y,int w,const W*label,const W*value,const W*detail,U32 color,int percentValue){
 panel(dc,x,y,w,141);text(dc,x+18,y+12,w-36,25,label,fontMedium,MUTED,DT_LEFT);
 text(dc,x+18,y+42,w-36,44,value,fontBig,TEXT,DT_LEFT);
 if(percentValue>=0)track(dc,x+18,y+92,w-36,percentValue,color);else line(dc,x+18,y+97,x+w-18,y+97,LINE,1);
 text(dc,x+18,y+105,w-36,25,detail,fontSmall,MUTED,DT_LEFT);
}
static void sensors_page(PTR dc){
 page_title(dc,L"Sensors",L"Live NVIDIA GPU readings and available Windows thermal sensors");
 int x=mx(),w=mw(),cw=(w-2*GAP)/3;W val[80],b[180],t[80];
 panel(dc,x,106,w,79);
 rounded(dc,x+16,123,43,43,10,DARKTEAL,DARKTEAL);icon(dc,1,x+27,134,TEAL);
 text(dc,x+73,112,w-91,33,nvGpuName[0]?nvGpuName:gpuCount?gpuNames[0]:L"No GPU detected",fontTitle,TEXT,DT_LEFT);
 pair(b,180,L"NVIDIA driver: ",nvDriver[0]?nvDriver:L"Unavailable");append(b,180,nvReady?L"  •  GPU 0 monitored via NVML":L"  •  Live NVIDIA readings unavailable");
 text(dc,x+73,146,w-91,25,b,fontSmall,MUTED,DT_LEFT);
 int y=199;int xs=x+cw+GAP,x3=x+2*(cw+GAP);
 if(gpuUtil<0)copy(val,80,L"—");else pct(val,80,gpuUtil);
 sensor_metric(dc,x,y,cw,L"GPU utilization",val,gpuUtil>=0?L"Current graphics activity":L"Not reported by NVML",TEAL,gpuUtil);
 if(gpuTemp<0)copy(val,80,L"—");else temp_label(val,80,gpuTemp);
 sensor_metric(dc,xs,y,cw,L"GPU temperature",val,gpuTemp>=0?L"Driver-reported GPU sensor":L"Not reported by NVML",WARN,-1);
 if(gpuMemPct<0)copy(val,80,L"—");else pct(val,80,gpuMemPct);
 if(gpuMemUsed!=UNKNOWN_U64){units(b,180,gpuMemUsed);append(b,180,L" used of ");units(t,80,gpuMemTotal);append(b,180,t);}else copy(b,180,L"VRAM unavailable");
 sensor_metric(dc,x3,y,w-2*(cw+GAP),L"GPU VRAM",val,b,PURPLE,gpuMemPct);
 y=354;int half=(w-GAP)/2;
 if(cpuTemp<0)copy(val,80,L"—");else temp_label(val,80,cpuTemp);
 sensor_metric(dc,x,y,half,L"CPU package temperature",val,cpuSensor[0]?cpuSensor:L"Optional hardware sensor provider not detected",TEAL,-1);
 if(zoneTemp<0)copy(val,80,L"—");else temp_label(val,80,zoneTemp);
 sensor_metric(dc,x+half+GAP,y,w-half-GAP,L"ACPI thermal zone",val,zoneTemp>=0?L"System thermal zone • NOT CPU package":L"No thermal zone reported",BLUE,-1);
 int bottom=509,h=floorY()-bottom;panel(dc,x,bottom,w,h);
 text(dc,x+18,bottom+11,w-36,26,L"Sensor availability",fontMedium,TEXT,DT_LEFT);
 wrap_text(dc,x+18,bottom+42,w-36,max(38,h-47),L"CPU package: requires a running LibreHardwareMonitor or OpenHardwareMonitor WMI provider. ACPI is a separate sensor. Live GPU data supports NVIDIA NVML only.",fontSmall,MUTED);
}
static void storage_page(PTR dc){
 page_title(dc,L"Drive health",L"Windows storage provider status and SMART prediction");
 int x=mx(),w=mw();W b[180],val[120];
 panel(dc,x,106,w,83);
 text(dc,x+18,116,w-36,28,L"SMART failure prediction",fontMedium,TEXT,DT_LEFT);
 if(smartCount>0){uint_label(b,180,(U64)smartWarnings,L" warning(s) across ");num(b,180,(U64)smartCount);append(b,180,L" reported drive instance(s)");}
 else copy(b,180,inventoryReady?L"No SMART prediction exposed by the Windows driver":L"Waiting for Windows inventory…");
 text(dc,x+18,149,w-176,26,b,fontNormal,MUTED,DT_LEFT);
 healthy_badge(dc,x+w-140,147,122,smartCount<=0?3:smartWarnings?2:0,smartCount<=0?L"Unavailable":smartWarnings?L"Warning":L"No warnings");
 int y=203,h=floorY()-y;panel(dc,x,y,w,h);
 text(dc,x+18,y+12,w-36,26,L"Physical drives",fontMedium,TEXT,DT_LEFT);text(dc,x+18,y+42,w-36,23,collectorMessage,fontSmall,MUTED,DT_LEFT);
 tableVisible=max(1,(h-110)/126);storageOffset=min(storageOffset,max(0,physicalCount-tableVisible));int rows=min(tableVisible,physicalCount-storageOffset);
 for(int i=0;i<rows;i++){
  Physical*d=&physical[storageOffset+i];int yy=y+70+i*126;
  line(dc,x+18,yy,x+w-18,yy,LINE,1);text(dc,x+18,yy+8,w-175,25,d->name[0]?d->name:L"Physical drive",fontMedium,TEXT,DT_LEFT);
  healthy_badge(dc,x+w-140,yy+8,122,physical_status(d->health),d->health[0]?d->health:L"Unavailable");
  copy(b,180,d->media[0]?d->media:L"Media unknown");append(b,180,L" • ");if(d->size!=UNKNOWN_U64){units(val,120,d->size);append(b,180,val);}else append(b,180,L"Capacity unavailable");text(dc,x+18,yy+35,w-36,20,b,fontSmall,MUTED,DT_LEFT);
  int c=(w-36)/4;const W*labels[]={L"Temperature",L"Wear",L"Power-on time",L"Read / write errors"};
  for(int j=0;j<4;j++)text(dc,x+18+j*c,yy+59,c-8,20,labels[j],fontSmall,MUTED,DT_LEFT);
  temp_label(b,180,d->temp);text(dc,x+18,yy+80,c-8,25,b,fontNormal,TEXT,DT_LEFT);
  uint_label(b,180,d->wear<0?UNKNOWN_U64:(U64)d->wear,L"%");text(dc,x+18+c,yy+80,c-8,25,b,fontNormal,TEXT,DT_LEFT);
  uint_label(b,180,d->hours,L" h");text(dc,x+18+2*c,yy+80,c-8,25,b,fontNormal,TEXT,DT_LEFT);
  if(d->readErrors==UNKNOWN_U64||d->writeErrors==UNKNOWN_U64)copy(b,180,L"Unavailable");else {uint_label(b,180,d->readErrors,L" / ");num(b,180,d->writeErrors);}
  text(dc,x+18+3*c,yy+80,c-8,25,b,fontNormal,TEXT,DT_LEFT);
 }
 if(!rows)wrap_text(dc,x+18,y+90,w-36,60,L"No physical drive reliability data is available yet. Some controllers do not expose SMART counters, and normal status does not guarantee drive reliability.",fontNormal,MUTED);
 b[0]=0;num(b,180,rows?storageOffset+1:0);append(b,180,L"–");num(b,180,storageOffset+rows);append(b,180,L" of ");num(b,180,physicalCount);append(b,180,L" physical drives • provider-reported");
 text(dc,x+18,y+h-34,w-245,28,b,fontSmall,MUTED,DT_LEFT);
}
static void table_search_bg(PTR dc,int x,int w){rounded(dc,x,106,max(120,w-345),36,7,CARD2,LINE);icon(dc,10,x+10,114,MUTED);}
static void drivers_page(PTR dc){
 page_title(dc,L"Drivers",L"Windows PnP driver inventory • inspect installed versions");
 int x=mx(),w=mw(),y=157,h=floorY()-y;table_search_bg(dc,x,w);panel(dc,x,y,w,h);
 int indexes[MAX_DRIVERS],count=0;for(int i=0;i<driverCount;i++)if(contains(driverList[i].name,driverQuery)||contains(driverList[i].className,driverQuery)||contains(driverList[i].version,driverQuery))indexes[count++]=i;
 int c2=x+w*48/100,c3=x+w*64/100,c4=x+w*83/100;
 text(dc,x+18,y+8,w*46/100,32,L"Device name",fontMedium,MUTED,DT_LEFT);
 text(dc,c2,y+8,w*15/100,32,L"Class",fontSmall,MUTED,DT_LEFT);text(dc,c3,y+8,w*18/100,32,L"Driver version",fontSmall,MUTED,DT_LEFT);text(dc,c4,y+8,w*16/100,32,L"Date",fontSmall,MUTED,DT_LEFT);
 tableVisible=max(1,(h-88)/36);driverOffset=min(driverOffset,max(0,count-tableVisible));int rows=min(tableVisible,count-driverOffset);
 for(int i=0;i<rows;i++){DriverInfo*d=&driverList[indexes[driverOffset+i]];int yy=y+46+i*36;if(i%2)fill(dc,x+1,yy,w-2,36,CARD2);line(dc,x+18,yy,x+w-18,yy,LINE,1);
  text(dc,x+18,yy,w*46/100-12,36,d->name,fontNormal,TEXT,DT_LEFT);text(dc,c2,yy,w*15/100,36,d->className,fontSmall,MUTED,DT_LEFT);text(dc,c3,yy,w*18/100,36,d->version,fontNormal,TEXT,DT_LEFT);text(dc,c4,yy,w*16/100-8,36,d->date[0]?d->date:L"Unknown",fontSmall,MUTED,DT_LEFT);
 }
 if(!rows)text(dc,x+18,y+57,w-36,30,inventoryReady?L"No matching drivers":collectorMessage,fontNormal,MUTED,DT_LEFT);
 W b[120];uint_label(b,120,count,L" matching  •  ");num(b,120,rows?driverOffset+1:0);append(b,120,L"–");num(b,120,driverOffset+rows);append(b,120,L"  •  No driver updates or changes");
 line(dc,x+18,y+h-37,x+w-18,y+h-37,LINE,1);text(dc,x+18,y+h-34,w-36,28,b,fontSmall,MUTED,DT_LEFT);
}
static W serviceShownNames[128][180];static int serviceShownCount,serviceRowY;
static void select_service_row(int x,int y){
 if(x<mx()||x>=mx()+mw()||y<serviceRowY)return;
 int i=(y-serviceRowY)/42;if(i>=0&&i<serviceShownCount){copy(serviceSelected,180,serviceShownNames[i]);copy(serviceMessage,160,service_allowance(serviceSelected)?L"Optional service • select Stop or Start":L"Protected by PulsePC • read-only");}
}
static void services_page(PTR dc){
 page_title(dc,L"Services",L"Inspect Windows services; selected optional services can be stopped or started");
 int x=mx(),w=mw(),y=157,h=floorY()-y-76;table_search_bg(dc,x,w);panel(dc,x,y,w,h);
 int indexes[MAX_SERVICES],count=0;
 for(int i=0;i<serviceCount;i++)if(contains(services[i].name,serviceQuery)||contains(services[i].display,serviceQuery))indexes[count++]=i;
 int c2=x+w*58/100,c3=x+w*77/100;
 text(dc,x+18,y+8,w*56/100,32,L"Windows service",fontMedium,MUTED,DT_LEFT);text(dc,c2,y+8,w*18/100,32,L"Status",fontSmall,MUTED,DT_LEFT);text(dc,c3,y+8,w*22/100,32,L"Control",fontSmall,MUTED,DT_LEFT);
 tableVisible=min(128,max(1,(h-88)/42));serviceOffset=min(serviceOffset,max(0,count-tableVisible));int rows=min(tableVisible,count-serviceOffset);serviceShownCount=rows;serviceRowY=y+46;
 for(int i=0;i<rows;i++){int idx=indexes[serviceOffset+i];Service*s=&services[idx];copy(serviceShownNames[i],180,s->name);int yy=serviceRowY+i*42;int selected=same(serviceSelected,s->name);
  if(selected)fill(dc,x+2,yy,w-4,42,DARKTEAL);else if(i%2)fill(dc,x+1,yy,w-2,42,CARD2);
  line(dc,x+18,yy,x+w-18,yy,LINE,1);text(dc,x+18,yy+1,w*56/100-12,24,s->display,fontNormal,TEXT,DT_LEFT);text(dc,x+18,yy+24,w*56/100-12,16,s->name,fontSmall,MUTED,DT_LEFT);
  text(dc,c2,yy,w*18/100,42,service_state(s->state),fontNormal,s->state==4?TEAL:MUTED,DT_LEFT);
  text(dc,c3,yy,w*22/100-8,42,service_allowance(s->name)?L"Optional":L"Protected",fontSmall,service_allowance(s->name)?TEXT:MUTED,DT_LEFT);
 }
 if(!rows)text(dc,x+18,y+57,w-36,30,serviceReady?L"No matching services":L"Service inventory unavailable",fontNormal,MUTED,DT_LEFT);
 W b[180];uint_label(b,180,count,L" matching  •  ");num(b,180,rows?serviceOffset+1:0);append(b,180,L"–");num(b,180,serviceOffset+rows);if(serviceCapped)append(b,180,L" • capped");
 text(dc,x+18,y+h-34,w-36,28,b,fontSmall,MUTED,DT_LEFT);
 int sy=floorY()-66;panel(dc,x,sy,w,66);pair(b,180,L"Selected: ",serviceSelected[0]?serviceSelected:L"None");text(dc,x+14,sy+6,w-292,24,b,fontMedium,TEXT,DT_LEFT);
 text(dc,x+14,sy+33,w-292,23,serviceMessage,fontSmall,MUTED,DT_LEFT);
}
