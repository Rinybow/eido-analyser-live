#define SAVED_LIMIT 200
typedef struct {W filename[48];U timestamp;} ArchiveEntry;
typedef struct {
 int count,skipped,limited,error;
 RunGroup trio,tera;
 SavedRun runs[SAVED_LIMIT];
} Archive;
static Archive saved;
static int browsing,loading,loaded,selected;
static W sourceDir[260];
static int archiveName(W *s){
 if(folderSize(s)!=36)return 0;
 W *pattern=L("Eido-xxxxxxxxxxxxxxxx-0000000000.csv");
 for(int i=0;i<36;i++){
  if(pattern[i]=='x'||pattern[i]=='0'){
   if(s[i]>='0'&&s[i]<='9')continue;
   if(pattern[i]=='x'&&s[i]>='a'&&s[i]<='f')continue;
   return 0;
  }
  if(s[i]!=pattern[i])return 0;
 }
 return 1;
}
static int readSaved(W *file,SavedRun *run){
 static char csv[2049];
 H f=CreateFileW(file,0x80000000u,1,NULL,3,0x00200000,NULL);
 if(f==(H)-1)return 0;
 D info[13]={0},got=0;
 int ok=GetFileType(f)==1&&GetFileInformationByHandle(f,info)&&!(info[0]&0x410)
   &&!info[8]&&info[9]&&info[9]<sizeof csv
   &&ReadFile(f,csv,info[9],&got,NULL)&&got==info[9];
 CloseHandle(f);
 if(!ok||memchr(csv,0,got))return 0;
 csv[got]=0;
 return parseSaved(csv,run);
}
static D loadArchive(H unused){
 static ArchiveEntry recent[SAVED_LIMIT];
 static W file[260];
 struct {D attr,created[2],access[2],written[2],hi,lo,reserved[2];W filename[260],shortName[14];} found;
 _Static_assert(sizeof found==592,"WIN32_FIND_DATAW");
 memset(&saved,0,sizeof saved);
 if(!validFolder(sourceDir)){saved.error=1;goto done;}
 D prefix=folderSize(sourceDir);
 memcpy(file,sourceDir,prefix*2);
 if(file[prefix-1]!='\\')file[prefix++]='\\';
 memcpy(file+prefix,L("Eido-*.csv"),sizeof(L"Eido-*.csv"));
 H search=FindFirstFileW(file,&found);
 if(search==(H)-1){saved.error=GetLastError()!=2;goto done;}
 int count=0;
 do{
  if(found.attr&0x410||found.hi||found.lo>2048||!archiveName(found.filename))continue;
  U stamp=((U)found.written[1]<<32)|found.written[0];
  int index=count;
  if(count==SAVED_LIMIT)saved.limited=1;
  while(index>0&&recent[index-1].timestamp<stamp){
   if(index<SAVED_LIMIT)recent[index]=recent[index-1];
   index--;
  }
  if(index==SAVED_LIMIT)continue;
  recent[index].timestamp=stamp;
  memcpy(recent[index].filename,found.filename,37*2);
  if(count<SAVED_LIMIT)count++;
 }while(FindNextFileW(search,&found));
 if(GetLastError()!=18)saved.error=1;
 FindClose(search);
 for(int i=0;i<count;i++){
  memcpy(file+prefix,recent[i].filename,37*2);
  SavedRun*r=&saved.runs[saved.count];
  if(!validFolder(sourceDir)||!readSaved(file,r)){saved.skipped++;continue;}
  W date[8]={0};
  FileTimeToSystemTime(&recent[i].timestamp,date);
  sprintf(r->date,"%04u-%02u-%02u  %02u:%02u",date[0],date[1],date[3],date[4],date[5]);
  if(savedKind(r)==3)groupRun(&saved.trio,savedTime(r));
  if(savedKind(r)==1)groupRun(&saved.tera,savedTime(r));
  saved.count++;
 }
done:
 enter();loaded=1;leave();
 return 0;
}
static void openArchive(void){
 browsing=1;selected=0;
 if(loading)return;
 memcpy(sourceDir,folder,sizeof folder);
 loading=1;
 H thread=CreateThread(NULL,0,loadArchive,NULL,0,NULL);
 if(thread)CloseHandle(thread);
 else{loading=0;memset(&saved,0,sizeof saved);saved.error=1;}
}
