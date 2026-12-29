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
 int height=LIST_TOP+16+(hist.count-firstRun(&hist))*(ROW_HEIGHT+DETAIL_HEIGHT);
 H screen=GetDC(win);if(!screen)return NULL;
 H dc=CreateCompatibleDC(screen),bmp=CreateCompatibleBitmap(screen,896,height);
 ReleaseDC(win,screen);
 H old=dc&&bmp?SelectObject(dc,bmp):NULL;
 if(old){
  SetBkMode(dc,1);rect(dc,0,0,896,height,BASE);
  paintSummary(dc,1);GdiFlush();SelectObject(dc,old);
 }else if(bmp){DeleteObject(bmp);bmp=NULL;}
 if(dc)DeleteDC(dc);
 return bmp;
}
static void exportNight(void){
 // Snapshot before opening a modal dialog. A new log event may arrive while it is open.
 H bitmap=nightBitmap();
 W pathOut[260]=L"Eido Analyser - Night.png";
 SaveDialog dialog={.size=sizeof dialog,.owner=win,.filter=L("PNG (*.png)\0*.png\0"),
  .index=1,.file=pathOut,.capacity=260,.defaultExt=L("png"),.flags=0x80000|0x800|8|2};
 int ok=0;
 if(bitmap){
  if(GetSaveFileNameW(&dialog)){
   int n=0;while(pathOut[n])n++;
   if(n>=4&&pathOut[n-4]=='.'&&(pathOut[n-3]|32)=='p'&&(pathOut[n-2]|32)=='n'&&(pathOut[n-1]|32)=='g')
    ok=savePng(bitmap,pathOut);
  }else ok=!CommDlgExtendedError();
  DeleteObject(bitmap);
 }
 if(!ok)MessageBoxA(win,T("Export impossible. Choisis un fichier .png accessible.","Export failed. Choose a writable .png file."),"Eido Analyser",48);
}
