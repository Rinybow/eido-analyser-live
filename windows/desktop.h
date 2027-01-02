static int autoCheck=1;
static int autoNight=1,toTray=1,diagnostics,advanced,summary,notice,persistError;
static U noticeUntil;
static D events;
static H appIcon;
static D taskbar;
static int hidden;
static int tray(D op){
 struct {D size;H w;D id,flags,message;H icon;char tip[64];} n={0};
 n.size=sizeof n;n.w=win;n.id=1;n.flags=7;n.message=0x8002;n.icon=appIcon;
 sprintf(n.tip,"Eido Analyser");
 return Shell_NotifyIconA(op,&n);
}
#define USERKEY ((H)(I)-2147483647)
#define PREFKEY "Software\\EidoAnalyser"
static void applyLock(void){
 SetWindowLongPtrA(hud,-20,0x08080088|(locked?32:0));
 EnableWindow(hud,!locked);
 SetWindowPos(hud,NULL,0,0,0,0,0x37);
}
static void prefs(int save){
 D v[12]={1,english,theme,1,alpha,locked,showClock,autoNight,toTray,diagnostics+2*autoCheck+4*!autoHud+8*saveRuns+16*!standby+32*scaleIndex+128*!showLast+256*!showShrine,0,0};
 D len=sizeof v;
 if(save){
  int r[4]={0};GetWindowRect(hud,r);v[10]=r[0];v[11]=r[1];
  H key=NULL;
  persistError=RegCreateKeyExA(USERKEY,PREFKEY,0,NULL,0,2,NULL,&key,NULL)!=0;
  if(key){
   persistError=RegSetKeyValueA(key,NULL,"Options",3,v,len)!=0;
   RegCloseKey(key);
  }
 }else if(!RegGetValueA(USERKEY,PREFKEY,"Options",8,NULL,v,&len)&&len==sizeof v&&v[0]==1){
  english=!!v[1];theme=v[2]<THEME_COUNT?(int)v[2]:0;alpha=v[4]==153||v[4]==204?v[4]:255;
  locked=!!v[5];showClock=!!v[6];autoNight=!!v[7];toTray=!!v[8];diagnostics=v[9]&1;autoCheck=(v[9]>>1)&1;autoHud=!(v[9]&4);saveRuns=!!(v[9]&8);standby=!(v[9]&16);scaleIndex=(v[9]>>5)&3;showLast=!(v[9]&128);showShrine=!(v[9]&256);
  int x=v[10],y=v[11];
  if(x>=-64000&&x<=64000&&y>=-64000&&y<=64000){
   int r[]={x,y,x+16,y+16};
   if(MonitorFromRect(r,0))SetWindowPos(hud,NULL,x,y,0,0,5);
  }
  applyLock();
 }
}
// Eight status codes in RAM. No strings, clocks, paths or credentials.
static void logState(int event){
 if(diagnostics)events=events*16+event;
}
#include "version.h"
enum { IDLE,CHECKING,CURRENT,NEWER,OLDER,UNAVAILABLE,FETCHING,READY,FAILED,INSTALLED,WRITE_ERROR,RESTORE_ERROR };
static int update,finished;
static D downloaded,expectedSize,progressBytes,progressTotal;
static int verifying,progressVerify;
static void progress(D bytes,D total,int checking){
 enter();downloaded=bytes;expectedSize=total;verifying=checking;leave();
}
static char latest[32],digest[65];
static unsigned char imageData[2097152];
static D imageSize;
static D lastHttp,remoteError;
// Repository identity stays fixed even if the old login is claimed by someone else.
#define REPO_API "/repositories/1504973666"
#define REPO_W L("/repositories/1504973666")
static int fromMain;
static D getRemote(W*server,W*url,void*dest,D cap){
 H h=WinHttpOpen(L("EidoAnalyser/0.17.1"),4,NULL,NULL,0),c=NULL,q=NULL;
 D disable=7,n=0,total=0,statusCode=0,len=4,got=0;
 U deadline=GetTickCount64()+30000;
 if(h&&WinHttpSetTimeouts(h,4000,4000,4000,5000))c=WinHttpConnect(h,server,443,0);
 if(c)q=WinHttpOpenRequest(c,L("GET"),url,NULL,NULL,NULL,0x00800000);
 if(q&&WinHttpSetOption(q,63,&disable,4)&&WinHttpSendRequest(q,L("Accept: application/vnd.github.raw+json\r\nCache-Control: no-cache\r\n"),(D)-1,NULL,0,0,0)&&WinHttpReceiveResponse(q,NULL)
    &&WinHttpQueryHeaders(q,19|0x20000000,NULL,&statusCode,&len,NULL)&&statusCode==200){
  D size=0;len=sizeof size;
  if(dest==imageData&&(!WinHttpQueryHeaders(q,5|0x20000000,NULL,&size,&len,NULL)||size>=cap))size=0;
  while(total<cap&&GetTickCount64()<deadline&&WinHttpReadData(q,(char*)dest+total,cap-total>16384?16384:cap-total,&n)){
   if(!n){got=total;break;}
   total+=n;
   if(dest==imageData)progress(total,size,0);
  }
 }
 if(url[sizeof(REPO_API)-1]){lastHttp=statusCode;remoteError=got?0:GetLastError();}
 if(q)WinHttpCloseHandle(q);
 if(c)WinHttpCloseHandle(c);
 if(h)WinHttpCloseHandle(h);
 return got;
}
// Reject the wrong executable format before computing the downloaded image digest.
static int windowsImage(const unsigned char *data,D size){
 if(size<1024||data[0]!='M'||data[1]!='Z')return 0;
 D offset=0;
 memcpy(&offset,data+60,4);
 if(offset<64||offset>size-96)return 0;
 const unsigned char*p=data+offset;
 return p[0]=='P'&&p[1]=='E'&&!p[2]&&!p[3]&&p[4]==0x64&&p[5]==0x86
   &&(p[22]&2)&&!(p[23]&0x20)&&p[24]==11&&p[25]==2;
}
static int verified(void){
 H alg=NULL;unsigned char hash[32];char hex[65];
 if(!windowsImage(imageData,imageSize)||!digest[0])return 0;
 if(BCryptOpenAlgorithmProvider(&alg,L("SHA256"),NULL,0))return 0;
 int rc=BCryptHash(alg,NULL,0,imageData,imageSize,hash,32);
 BCryptCloseAlgorithmProvider(alg,0);
 if(rc)return 0;
 for(int i=0;i<32;i++)sprintf(hex+i*2,"%02x",(unsigned)hash[i]);
 return !strcmp(hex,digest);
}
// Browser shortcut only. Update requests still use the repository ID.
#define PROJECT_PAGE "https://github.com/Rinybow/eido-analyser-live"
static D updateWorker(H download){
 static char response[131072];
 int result=UNAVAILABLE;
 if(!download){
  fromMain=1;
  D n=getRemote(L("api.github.com"),L("/repositories/1504973666/contents/downloads/version.json?ref=main"),response,sizeof response-1);
  response[n]=0;
  int cmp=memchr(response,0,n)?-2:releaseInfo(response,latest,digest);
  if(cmp==-2||(cmp==1&&!digest[0])){
   fromMain=0;
   n=getRemote(L("api.github.com"),L("/repositories/1504973666/releases/latest"),response,sizeof response-1);
   response[n]=0;cmp=memchr(response,0,n)?-2:releaseInfo(response,latest,digest);
  }
  result=cmp==1?NEWER:cmp==0?CURRENT:cmp==-1?OLDER:UNAVAILABLE;
 }else if(compareTag(latest)==1&&digest[0]){
  W url[192];char ascii[192];
  int n=fromMain?sprintf(ascii,REPO_API "/contents/downloads/EidoAnalyser.exe?ref=main"):sprintf(ascii,REPO_API "/contents/downloads/EidoAnalyser.exe?ref=refs/tags/%s",latest);
  for(int i=0;i<=n;i++)url[i]=(W)ascii[i];
  imageSize=getRemote(L("api.github.com"),url,imageData,sizeof imageData);
  progress(imageSize,imageSize,1);
  result=verified()?READY:FAILED;
 }
 enter();finished=result;leave();
 return 0;
}
static void checkNow(int download){
 if(update==CHECKING||update==FETCHING||update==INSTALLED||update==RESTORE_ERROR)return;
 if(download&&update!=NEWER&&update!=FAILED)return;
 progress(0,0,0);progressBytes=progressTotal=0;progressVerify=0;
 update=download?FETCHING:CHECKING;
 H t=CreateThread(NULL,0,updateWorker,(H)(I)download,0,NULL);
 if(t)CloseHandle(t);else update=UNAVAILABLE;
}
// Keep a read handle without write/delete sharing while launching the verified EXE.
static W installedPath[1024],backupPath[1056];
static int restartFailed;
static D originalId[13];
typedef struct {
 D size;W *reserved,*desktop,*title;D values[8];unsigned short show,len;
 H bytes,stdinHandle,stdoutHandle,stderrHandle;
} Startup;
static H oldProcess,oldBinary;
static int cleanupTries;
// Transfer the exact backup handle, never accept a path to delete.
static H backupHandle(void){
 H file=CreateFileW(backupPath,0x10080,7,NULL,3,0x00200000,NULL);
 if(file==(H)-1)return NULL;
 D id[13];
 if(GetFileInformationByHandle(file,id)&&!(id[0]&0x410)&&id[10]==1&&
    id[7]==originalId[7]&&id[11]==originalId[11]&&id[12]==originalId[12]&&
    SetHandleInformation(file,1,1))return file;
 CloseHandle(file);return NULL;
}
static void receiveBackup(void){
 if(lstrcmpW(GetCommandLineW(),L("EidoAnalyser --finish-update")))return;
 Startup start={0};GetStartupInfoW(&start);
 if(!(start.values[7]&0x100)||!GetProcessId(start.stdoutHandle)||GetFileType(start.stdinHandle)!=1)return;
 oldProcess=start.stdoutHandle;oldBinary=start.stdinHandle;
 SetHandleInformation(oldProcess,1,0);SetHandleInformation(oldBinary,1,0);
}
static void retireBackup(void){
 if(!oldProcess)return;
 D remove=1;
 if(WaitForSingleObject(oldProcess,0)==0&&SetFileInformationByHandle(oldBinary,4,&remove,sizeof remove)){
  CloseHandle(oldBinary);CloseHandle(oldProcess);oldProcess=oldBinary=NULL;
 }else if(++cleanupTries>=60){
  CloseHandle(oldBinary);CloseHandle(oldProcess);oldProcess=oldBinary=NULL;
 }
}
static H checkedFile(W*pathName){
 static unsigned char buf[16384];
 H f=CreateFileW(pathName,0x80000000u,1,NULL,3,0x00200000,NULL);
 if(f==(H)-1)return NULL;
 D a[13]={0},got=0;
 int ok=GetFileType(f)==1&&GetFileInformationByHandle(f,a)&&!(a[0]&0x410)&&!a[8]&&a[9]==imageSize;
 for(D pos=0;ok&&pos<imageSize;){
  D want=imageSize-pos>sizeof buf?sizeof buf:imageSize-pos;
  ok=ReadFile(f,buf,want,&got,NULL)&&got==want;
  if(ok)for(D i=0;i<got;i++)if(buf[i]!=imageData[pos+i]){ok=0;break;}
  pos+=want;
 }
 if(ok)return f;
 CloseHandle(f);return NULL;
}
static void restartInstalled(void){
 H f=verified()?checkedFile(installedPath):NULL;
 restartFailed=1;
 if(!f)return;
 Startup start={0};
 W command[]=L"EidoAnalyser --finish-update";
 H self=GetCurrentProcess(),parent=NULL,file=backupHandle();
 int transfer=file&&DuplicateHandle(self,self,self,&parent,0x101000,1,0);
 if(transfer){
  start.values[7]=0x100; // STARTF_USESTDHANDLES, GUI process has no console.
  start.stdinHandle=file;start.stdoutHandle=parent;
 }
 struct {H process,thread;D pid,tid;} process={0};
 _Static_assert(sizeof start==104,"STARTUPINFOW layout");
 start.size=sizeof start;
 int launched=CreateProcessW(installedPath,transfer?command:NULL,NULL,NULL,transfer,0,NULL,NULL,&start,&process);
 if(file)CloseHandle(file);
 if(parent)CloseHandle(parent);
 CloseHandle(f);
 if(launched){
  CloseHandle(process.thread);
  WaitForInputIdle(process.process,10000);
  int alive=WaitForSingleObject(process.process,0)==258;
  CloseHandle(process.process);
  if(!alive)return;

  if(hidden)tray(2);
  ExitProcess(0);
 }
}
static void suffix(W*pathName,D n,char*ext,int index){
 char name[32];
 if(index)sprintf(name,".%d%s",index,ext);
 else sprintf(name,"%s",ext);
 for(int i=0;;i++){pathName[n+i]=(W)name[i];if(!name[i])break;}
}
static int installUpdate(void){
 static W tmp[1056];
 D n=GetModuleFileNameW(NULL,installedPath,1024),written=0;
 if(!n||n>=1024||installedPath[1]!=':'||!verified()||compareTag(latest)!=1)return WRITE_ERROR;
 W drive[]={installedPath[0],':','\\',0};
 if(GetDriveTypeW(drive)!=3||(GetFileAttributesW(installedPath)&0x410))return WRITE_ERROR;
 H original=CreateFileW(installedPath,128,7,NULL,3,0x00200000,NULL);
 if(original==(H)-1)return WRITE_ERROR;
 int identified=GetFileInformationByHandle(original,originalId);
 CloseHandle(original);
 if(!identified||originalId[0]&0x410)return WRITE_ERROR;
 memcpy(tmp,installedPath,n*2);memcpy(backupPath,installedPath,n*2);
 H f=(H)-1;
 for(int i=0;i<100;i++){
  suffix(tmp,n,".new",i);
  f=CreateFileW(tmp,0x40000000,0,NULL,1,128,NULL);
  if(f!=(H)-1||GetLastError()!=80)break;
 }
 if(f==(H)-1)return WRITE_ERROR;
 int ok=WriteFile(f,imageData,imageSize,&written,NULL)&&written==imageSize&&FlushFileBuffers(f);
 CloseHandle(f);
 f=ok?checkedFile(tmp):NULL;
 if(!f){DeleteFileW(tmp);return WRITE_ERROR;}
 CloseHandle(f);
 int moved=0;
 for(int i=0;i<100;i++){
  suffix(backupPath,n,"." VERSION ".bak",i);
  if(MoveFileW(installedPath,backupPath)){moved=1;break;}
  D err=GetLastError();if(err!=80&&err!=183)break;
 }
 if(!moved){DeleteFileW(tmp);return WRITE_ERROR;}
 if(!MoveFileW(tmp,installedPath)){
  if(!MoveFileW(backupPath,installedPath))return RESTORE_ERROR;
  DeleteFileW(tmp);return WRITE_ERROR;
 }
 f=checkedFile(installedPath);
 if(!f)return RESTORE_ERROR;
 CloseHandle(f);return INSTALLED;
}
static int available(void){
 return update==INSTALLED||update==NEWER||update==FAILED||update==READY||update==WRITE_ERROR;
}
