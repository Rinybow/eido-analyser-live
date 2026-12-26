// Fixed CSV schema. Only numeric values and known results can reach the UI.
#define CSV_V10 "Eidolon,Result,Water_ms,Limb2_ms,Limb3_ms,Limb4_ms,Limb5_ms,Limb6_ms,Capshot_ms,RealTime_ms,Extraction_ms"
#define CSV_V12 CSV_V10 ",TeraOnly_ms"
#define CSV_CURRENT CSV_V12 ",LastLimb_ms,Shrine_ms"
enum { REAL_MS=7, EXIT_MS, TERA_MS, LAST_MS, SHRINE_MS, FIELD_COUNT };
typedef struct {
 int count,result[3],time[3][FIELD_COUNT];
 char date[40];
} SavedRun;
static int consume(char**cursor,const char*token){
 U length=strlen(token);
 if(strncmp(*cursor,token,length))return 0;
 *cursor+=length;
 return 1;
}
static int readValue(char **cursor,int *value){
 char *p=*cursor;
 *value=NONE;
 if(*p==','||*p=='\r'||*p=='\n'||!*p)return 1;
 int negative=*p=='-';
 if(negative)p++;
 if(*p<'0'||*p>'9')return 0;
 int n=0;
 while(*p>='0'&&*p<='9'){
  if(n>8640000)return 0;
  n=10*n+*p++-'0';
 }
 *value=negative?-n:n;
 *cursor=p;
 return 1;
}
static int newline(char**p){
 return consume(p,"\r\n")||consume(p,"\n");
}
static int parseSaved(char *p,SavedRun *run){
 int fields=consume(&p,CSV_CURRENT)?FIELD_COUNT:consume(&p,CSV_V12)?10:consume(&p,CSV_V10)?9:0;
 if(!fields||!newline(&p))return 0;
 run->count=0;
 while(*p){
  int i=run->count;
  if(i>=3||!consume(&p,i==0?"Teralyst,":i==1?"Gantulyst,":"Hydrolyst,"))return 0;
  int result=consume(&p,"Capture")?1:consume(&p,"Kill")?2:consume(&p,"Unfinished")?0:-1;
  if(result<0)return 0;
  run->result[i]=result;
  for(int k=0;k<FIELD_COUNT;k++){
   run->time[i][k]=NONE;
   if(k<fields&&(!consume(&p,",")||!readValue(&p,&run->time[i][k])))return 0;
  }
  if(*p&&!newline(&p))return 0;
  run->count++;
 }
 return run->count>0;
}
static int savedKind(SavedRun*r){
 if(r->count==3&&r->result[0]==1&&r->result[1]==1&&r->result[2]==1)return 3;
 if(r->count==1&&r->result[0]==1)return 1;
 return 0;
}
static int savedTime(SavedRun*r){
 int kind=savedKind(r);
 return kind==3?r->time[0][REAL_MS]:kind==1?r->time[0][TERA_MS]:NONE;
}
typedef struct {int count,timed,best,average;I sum;} RunGroup;
static void groupRun(RunGroup*g,int time){
 g->count++;
 if(time<=0)return;
 if(!g->timed||time<g->best)g->best=time;
 g->sum+=time;
 g->timed++;
 g->average=(int)((g->sum+g->timed/2)/g->timed);
}
