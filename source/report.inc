/* Local structured diagnostic report and dependency-free PDF writer. */
static void report_line(const W*t){append(report,32000,t);append(report,32000,L"\r\n");}
static void report_field(const W*k,const W*v){append(report,32000,k);append(report,32000,L": ");report_line(v);}
static unsigned char pdf[262144],pdfStream[32768];static char *outBytes;
static U32 outCap,outPos,pdfSize,pdfOffsets[80];
static int outError;
static W pdfLines[720][85];static int pdfLineCount;
static void out_init(unsigned char*b,U32 cap){outBytes=(char*)b;outCap=cap;outPos=0;outError=0;}
static void out_ch(char c){if(outPos<outCap)outBytes[outPos++]=c;else outError=1;}
static void out_str(const char*s){while(*s)out_ch(*s++);}
static void out_num(U32 n){char b[12];int i=0;do{b[i++]='0'+n%10;n/=10;}while(n);while(i)out_ch(b[--i]);}
static void out_fixed10(U32 n){char b[10];for(int i=9;i>=0;i--){b[i]='0'+n%10;n/=10;}for(int i=0;i<10;i++)out_ch(b[i]);}
static void pdf_literal(const W*s){
 out_ch('(');
 for(;*s;s++){
  W c=*s;if(c==L'('||c==L')'||c==L'\\'){out_ch('\\');out_ch((char)c);}
  else if(c>=32&&c<127)out_ch((char)c);
  else if(c==0xb0)out_str("\\260");
  else if(c==0x2013||c==0x2014||c==0x2022)out_ch('-');
  else if(c==0x2026)out_str("...");
  else if(c>=160&&c<=255){out_ch('\\');out_ch('0'+((c>>6)&7));out_ch('0'+((c>>3)&7));out_ch('0'+(c&7));}
  else out_ch('?');
 }
 out_ch(')');
}
static void split_report(void){
 pdfLineCount=0;const W*p=report;
 while(*p&&pdfLineCount<720){
  const W*start=p;while(*p&&*p!=L'\r'&&*p!=L'\n')p++;
  int n=(int)(p-start);
  if(!n)pdfLines[pdfLineCount++][0]=0;
  while(n>0&&pdfLineCount<720){
   int take=min(n,82);if(n>82){int i=82;while(i>40&&start[i]!=L' ')i--;if(i>40)take=i;}
   W*d=pdfLines[pdfLineCount++];for(int i=0;i<take;i++)d[i]=start[i];d[take]=0;start+=take;n-=take;while(n>0&&*start==L' '){start++;n--;}
  }
  if(*p==L'\r')p++;
  if(*p==L'\n')p++;
 }
}
static void pdf_line(int x,int y,const W*s,int bold){
 out_str("BT /F");out_ch(bold?'2':'1');out_str(bold?" 16 Tf ":" 9.5 Tf ");out_num((U32)x);out_ch(' ');out_num((U32)y);out_str(" Td ");pdf_literal(s);out_str(" Tj ET\n");
}
static void obj_start(int n){pdfOffsets[n]=outPos;out_num((U32)n);out_str(" 0 obj\n");}
static int generate_pdf(void){
 split_report();int pages=max(1,(pdfLineCount+45)/46),objects=4+2*pages;
 if(objects>=80)return 0;
 out_init(pdf,sizeof(pdf));out_str("%PDF-1.4\n%");out_ch((char)0xe2);out_ch((char)0xe3);out_ch((char)0xcf);out_ch((char)0xd3);out_str("\n");
 obj_start(1);out_str("<< /Type /Catalog /Pages 2 0 R >>\nendobj\n");
 obj_start(2);out_str("<< /Type /Pages /Count ");out_num((U32)pages);out_str(" /Kids [");for(int i=0;i<pages;i++){out_num((U32)(5+2*i));out_str(" 0 R ");}out_str("] >>\nendobj\n");
 obj_start(3);out_str("<< /Type /Font /Subtype /Type1 /BaseFont /Courier /Encoding /WinAnsiEncoding >>\nendobj\n");
 obj_start(4);out_str("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold /Encoding /WinAnsiEncoding >>\nendobj\n");
 for(int i=0;i<pages;i++){
  int pn=5+2*i;obj_start(pn);out_str("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] /Resources << /Font << /F1 3 0 R /F2 4 0 R >> >> /Contents ");out_num((U32)(pn+1));out_str(" 0 R >>\nendobj\n");
  U32 savedPos=outPos;int savedError=outError;out_init(pdfStream,sizeof(pdfStream));
  out_str("0.07 0.13 0.20 rg 0 755 595 87 re f\n0.27 0.86 0.71 rg 0 751 595 4 re f\n1 1 1 rg\n");
  pdf_line(42,797,L"PulsePC | Diagnostic Report",1);pdf_line(42,776,L"Local PC health and troubleshooting snapshot",0);
  out_str("0.09 0.15 0.22 rg\n");
  for(int j=0;j<46&&i*46+j<pdfLineCount;j++)pdf_line(42,729-j*14,pdfLines[i*46+j],0);
  W pageText[80]=L"PulsePC Desktop v3.0  |  Page ";num(pageText,80,(U64)i+1);append(pageText,80,L" / ");num(pageText,80,pages);
  out_str("0.55 0.62 0.70 RG 42 61 m 553 61 l S\n0.35 0.42 0.52 rg\n");pdf_line(42,44,pageText,0);
  U32 streamSize=outPos;int streamError=outError;outBytes=(char*)pdf;outCap=sizeof(pdf);outPos=savedPos;outError=savedError||streamError;
  obj_start(pn+1);out_str("<< /Length ");out_num(streamSize);out_str(" >>\nstream\n");
  for(U32 k=0;k<streamSize;k++)out_ch((char)pdfStream[k]);
  out_str("endstream\nendobj\n");
 }
 U32 xref=outPos;out_str("xref\n0 ");out_num(objects+1);out_str("\n0000000000 65535 f \n");
 for(int i=1;i<=objects;i++){out_fixed10(pdfOffsets[i]);out_str(" 00000 n \n");}
 out_str("trailer\n<< /Size ");out_num(objects+1);out_str(" /Root 1 0 R >>\nstartxref\n");out_num(xref);out_str("\n%%EOF\n");
 pdfSize=outPos;return !outError;
}
static void make_report(void){
 W b[250],t[64];report[0]=0;report_line(L"PulsePC Desktop | Diagnostic report");clock_text(t,64);report_field(L"Generated",t);report_field(L"CPU",cpuName);report_field(L"Windows build",osBuild[0]?osBuild:L"Unavailable");
 uint_label(b,250,(U64)cores,L"");report_field(L"Logical processors",b);
 if(ramTotal)units(b,250,ramTotal);else copy(b,250,L"Unavailable");report_field(L"Installed memory",b);
 for(int i=0;i<gpuCount;i++)report_field(L"Display adapter",gpuNames[i]);
 report_field(L"NVIDIA driver version",nvDriver[0]?nvDriver:L"Unavailable");
 if(gpuMemTotal!=UNKNOWN_U64){units(b,250,gpuMemUsed);append(b,250,L" used of ");units(t,64,gpuMemTotal);append(b,250,t);}else copy(b,250,L"Unavailable");report_field(L"GPU memory",b);
 report_field(L"CPU sensor name",cpuSensor[0]?cpuSensor:L"Not reported");temp_label(b,250,zoneTemp);report_field(L"ACPI thermal zone (not CPU package)",b);
 report_line(L"");report_line(L"CURRENT READ-ONLY CHECKS");
 for(int i=0;i<checkCount;i++){Check*c=&checkList[i];copy(b,250,c->detail);append(b,250,L" - ");append(b,250,status_text(c->state));report_field(c->title,b);}
 report_line(L"");report_line(L"TROUBLESHOOTING RECOMMENDATIONS (RULE-BASED)");
 for(int i=0;i<checkCount;i++){report_field(checkList[i].title,checkList[i].advice);}
 report_line(L"");report_line(L"WINDOWS PHYSICAL DISK RELIABILITY");
 for(int i=0;i<physicalCount;i++){
  Physical*d=&physical[i];report_field(L"Drive",d->name);report_field(L"Reported health",d->health);temp_label(b,250,d->temp);report_field(L"Temperature",b);uint_label(b,250,d->wear<0?UNKNOWN_U64:(U64)d->wear,L"%");report_field(L"Reported wear",b);uint_label(b,250,d->hours,L" h");report_field(L"Power-on hours",b);uint_label(b,250,d->readErrors,L"");report_field(L"Reported read errors",b);uint_label(b,250,d->writeErrors,L"");report_field(L"Reported write errors",b);
 }
 if(!physicalCount)report_line(L"No physical drive data reported by Windows provider.");
 report_line(L"");report_line(L"DRIVER INVENTORY (first 40 matching devices)");
 for(int i=0;i<min(driverCount,40);i++){DriverInfo*d=&driverList[i];copy(b,250,d->className);append(b,250,L" / ");append(b,250,d->version);append(b,250,L" / ");append(b,250,d->date);report_field(d->name,b);}
 if(!driverCount)report_line(L"Driver inventory unavailable or still collecting.");
 report_line(L"");report_line(L"Limitations: Read-only snapshot. Thresholds are illustrative, not a hardware failure prediction. Windows storage and SMART coverage varies. No malware scan, stress test or repair performed. No service changes are recommended automatically.");
}
static void export_report(void){
 run_checks();make_report();
 copy(pathBuffer,1024,L"PulsePC_Diagnostic_Report.pdf");OPENFILENAMEW o={0};
 const W filter[]=L"PDF documents (*.pdf)\0*.pdf\0Text documents (*.txt)\0*.txt\0";
 o.size=sizeof(o);o.owner=mainWindow;o.filter=filter;o.filterIndex=1;o.file=pathBuffer;o.maxFile=1024;o.title=L"Save diagnostic report";o.defExt=L"pdf";o.flags=0x00080000u|0x00000800u|2u;
 if(!A.GetSaveFileNameW(&o))return;
 int n=length(pathBuffer),isText=o.filterIndex==2||(n>=4&&same(pathBuffer+n-4,L".txt"));
 if(isText&&!(n>=4&&same(pathBuffer+n-4,L".txt"))){if(n>=4&&same(pathBuffer+n-4,L".pdf"))pathBuffer[n-4]=0;append(pathBuffer,1024,L".txt");}
 if(!isText&&!(n>=4&&same(pathBuffer+n-4,L".pdf"))){append(pathBuffer,1024,L".pdf");}
 if(!isText&&!generate_pdf()){A.MessageBoxW(mainWindow,L"Unable to generate PDF report.",L"PulsePC",0x10);return;}
 PTR h=A.CreateFileW(pathBuffer,0x40000000u,0,0,2,0x80,0);
 if(h==INVALID_HANDLE){A.MessageBoxW(mainWindow,L"Unable to create the report file.",L"PulsePC",0x10);return;}
 U32 written=0,expected=isText?(U32)(length(report)*2):pdfSize;BOOL ok=1;
 if(isText){U16 bom=0xfeff;ok=A.WriteFile(h,&bom,2,&written,0)&&written==2;}
 if(ok)ok=A.WriteFile(h,isText?(void*)report:(void*)pdf,expected,&written,0)&&written==expected;
 A.CloseHandle(h);A.MessageBoxW(mainWindow,ok?L"Diagnostic report saved.":L"The report could not be written completely.",L"PulsePC",ok?0x40:0x10);
}
