// OPENFILENAMEW on Windows x64.
typedef struct {
 D size;H owner,instance;W *filter,*custom;D customSize,index;
 W*file;D capacity;W*title;D titleSize;W *dir,*caption;
 D flags;W offset,extension;W*defaultExt;H data,hook,templateName,reserved;
 D reservedSize,extraFlags;
} SaveDialog;
_Static_assert(sizeof(SaveDialog)==152,"OPENFILENAMEW");
static int savePng(H bitmap,W*file){
 // Windows GDI+ PNG encoder CLSID.
 D encoder[]={0x557cf406,0x11d31a04,0x0000739a,0x2ef31ef8};
 struct {D version;H callback;int background,external;} options={1,NULL,0,1};
 U token=0;H image=NULL;int ok=0;
 if(GdiplusStartup(&token,&options,NULL))return 0;
 if(!GdipCreateBitmapFromHBITMAP(bitmap,NULL,&image)){
  ok=!GdipSaveImageToFile(image,file,encoder,NULL);
  GdipDisposeImage(image);
 }
 GdiplusShutdown(token);return ok;
}
static H nightBitmap(void){
 enum { BANNER=72 };
 int height=BANNER+LIST_TOP+16+(hist.count-firstRun(&hist))*(ROW_HEIGHT+DETAIL_HEIGHT);
 H screen=GetDC(win);if(!screen)return NULL;
 H dc=CreateCompatibleDC(screen),bmp=CreateCompatibleBitmap(screen,896,height);
 ReleaseDC(win,screen);
 H old=dc&&bmp?SelectObject(dc,bmp):NULL;
 if(old){
  SetBkMode(dc,1);backdrop(dc,896,height);
  W stamp[8];GetLocalTime(stamp);
  char caption[100];
  sprintf(caption,"%s  %04d-%02d-%02d   %02d:%02d",T("Exporté le","Exported"),stamp[0],stamp[1],stamp[3],stamp[4],stamp[5]);
  rect(dc,0,0,896,BANNER,SURFACE);rect(dc,0,BANNER-2,896,2,OK);
  DrawIconEx(dc,22,17,appIcon,36,36,0,NULL,3);
  label(dc,70,20,medium,WHITE,"Eido Analyser");
  if(summarize(&hist).winner>=0){
   goldStar(dc,342,34);label(dc,364,24,font,GOLD,T("Meilleure run","Best run"));
  }
  label(dc,631,24,font,DIM,caption);
  SetViewportOrgEx(dc,0,BANNER,NULL);
  paintSummary(dc,1);GdiFlush();SelectObject(dc,old);
 }else if(bmp){DeleteObject(bmp);bmp=NULL;}
 if(dc)DeleteDC(dc);
 return bmp;
}
static void exportNight(void){
 // Snapshot before opening a modal dialog. A new log event may arrive while it is open.
 H bitmap=nightBitmap();
 W pathOut[260]=L"Eido Analyser - Night.png";
 if(!english)memcpy(pathOut,L("Eido Analyser - Nuit.png"),sizeof L"Eido Analyser - Nuit.png");
 SaveDialog dialog={.size=sizeof dialog,.owner=win,.filter=L("PNG (*.png)\0*.png\0"),
  .index=1,.file=pathOut,.capacity=260,.defaultExt=L("png"),.flags=0x80000|0x800|8|2};
 int ok=0;
 if(bitmap){
  if(GetSaveFileNameW(&dialog)){
   int n=0;while(pathOut[n])n++;
   if(n>=4&&pathOut[n-4]=='.'&&(pathOut[n-3]|32)=='p'&&(pathOut[n-2]|32)=='n'&&(pathOut[n-1]|32)=='g')
    {ok=savePng(bitmap,pathOut);if(ok)notifyUser(T("Bilan PNG enregistré","Night PNG saved"));}
  }else ok=!CommDlgExtendedError();
  DeleteObject(bitmap);
 }
 if(!ok)notifyUser(T("Export impossible · Vérifie le dossier","Export failed · Check folder access"));
}
// Standard CF_DIB works with image editors and chat apps without a temporary file.
static int copyNight(void){
 int height=72+LIST_TOP+16+(hist.count-firstRun(&hist))*(ROW_HEIGHT+DETAIL_HEIGHT);
 H bmp=nightBitmap();if(!bmp)return 0;
 H dc=GetDC(win),mem=GlobalAlloc(2,40+896*4*height);
 D*data=mem?GlobalLock(mem):NULL;
 int ok=0;
 if(data){
  D header[10]={40,896,(D)height,0x200001,0};
  memcpy(data,header,40);
  int lines=dc?GetDIBits(dc,bmp,0,height,data+10,data,0):0;
  GlobalUnlock(mem);
  if(lines==height&&OpenClipboard(win)){
   ok=EmptyClipboard()&&SetClipboardData(8,mem)!=NULL;
   CloseClipboard();
  }
 }
 if(!ok&&mem)GlobalFree(mem);
 if(dc)ReleaseDC(win,dc);
 DeleteObject(bmp);return ok;
}
