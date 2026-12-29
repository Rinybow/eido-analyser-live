#include "night.h"
// Separate worker. Only fixed-size numeric records may cross this boundary.
#define SERVER L("eido-analyser.onrender.com")
#define MAXWIRE 30000
static H lock,wake,notificationWindow;
// Successful replies include unchanged snapshots. No extra network requests.
static U lastReply;
static int syncState(int session,int response,U age){
 if(!session)return 0;
 if(response==2)return 3;
 return response==1&&age<8000?1:2;
}
static int mode,generation,revision,status,latency;
static char code[33],secret[33],out[MAXWIRE],in[MAXWIRE],body[MAXWIRE+100];
static History outbound,received,copyNet;
static int seq,seen,connections;
static W viewerHeader[160];
static D replyCount,heldMs,acknowledged,probeSupport;
static H probeWake;
static int probeEnabled,peerMs;
static char retire[33];
static int retiring;
static int headerEnd;
static void prepareHeaders(int client){
 W *src=L("Content-Type: application/x-eido-live\r\n");
 int n=0;
 while(*src)viewerHeader[n++]=*src++;
 unsigned char random[16];
 if(client&&!BCryptGenRandom(NULL,random,16,2)){
  src=L("X-Eido-Wait: 1\r\nX-Eido-Viewer: ");
  while(*src)viewerHeader[n++]=*src++;
  for(int i=0;i<16;i++){
   viewerHeader[n++]="0123456789abcdef"[random[i]>>4];
   viewerHeader[n++]="0123456789abcdef"[random[i]&15];
  }
  viewerHeader[n++]=13;viewerHeader[n++]=10;
 }
 headerEnd=n;viewerHeader[n]=0;
}
static void enter(void){AcquireSRWLockExclusive(&lock);}
static void leave(void){ReleaseSRWLockExclusive(&lock);}
static int hexok(char*s){
 if(strlen(s)!=32)return 0;
 for(;*s;s++)if(!((*s>='0'&&*s<='9')||(*s>='a'&&*s<='f')))return 0;
 return 1;
}
static void snapshot(void){
 int n=hist.count;
 if(n&&bootUTC){
  U utc;GetSystemTimeAsFileTime(&utc);
  I age=(I)(utc/10000)-11644473600000LL-bootUTC-hist.runs[n-1].enc;
  if(age>CETUS_NIGHT_MS)n=0;
 }
 int first=n?n-1:0;
 while(first>0&&hist.runs[n-1].enc>=hist.runs[first-1].enc&&hist.runs[n-1].enc-hist.runs[first-1].enc<=CETUS_NIGHT_MS&&n-first<16)first--;
 enter();outbound.count=n-first;memcpy(outbound.runs,hist.runs+first,(n-first)*sizeof(Run));revision++;leave();SetEvent(wake);
}
static int encode(History*h){
 char*p=out;
 for(int i=0;i<h->count;i++){
  int data[45];memcpy(data,h->runs+i,sizeof data);
  for(int j=0;j<45;j++)p+=sprintf(p,"%d%c",data[j],j==44?';':',');
 }
 *p=0;return p-out;
}
_Static_assert(sizeof(Run)==45*4,"Wire layout");
static int decode(char*p,History*h){
 h->count=0;
 while(*p){
  if(h->count>=16)return 0;
  int data[45];
  for(int i=0;i<45;i++){
   if(*p<'0'||*p>'9')return 0;
   int t=0;
   while(*p>='0'&&*p<='9'){if(t>199999999)return 0;t=t*10+*p++-'0';}
   if(*p++!=(i==44?';':','))return 0;
   data[i]=t;
  }
  memcpy(h->runs+h->count++,data,sizeof data);
 }
 return 1;
}
// Isolate host acknowledgements from timing uploads. No work in solo mode.
static D probeWorker(H unused){
 int previous=-1,ack=0;
 H http=NULL,connection=NULL;
 D delay=(D)-1;
 for(;;){
  WaitForSingleObject(probeWake,delay);
  char request[64],response[24]={0};
  enter();
  int active=mode==1&&probeEnabled,g=generation;
  if(g!=previous){ack=0;previous=g;}
  int length=sprintf(request,"P%s:%d",secret,ack);
  leave();
  if(!active){
   if(connection)WinHttpCloseHandle(connection);
   if(http)WinHttpCloseHandle(http);
   http=connection=NULL;delay=(D)-1;continue;
  }
  if(!http){
   http=WinHttpOpen(L("EidoAnalyser/1"),1,NULL,NULL,0);
   if(http)WinHttpSetTimeouts(http,3500,3500,3500,6000);
  }
  if(http&&!connection)connection=WinHttpConnect(http,SERVER,443,0);
  H q=connection?WinHttpOpenRequest(connection,L("POST"),L("/api/live-v1"),NULL,NULL,NULL,0x00800000):NULL;
  D disabled=7,rc=0,size=4,n=0;
  delay=2500;
  if(q&&WinHttpSetOption(q,63,&disabled,4)&&WinHttpSendRequest(q,L("Content-Type: application/x-eido-live\r\n"),(D)-1,request,length,length,0)
    &&WinHttpReceiveResponse(q,NULL)&&WinHttpQueryHeaders(q,19|0x20000000,NULL,&rc,&size,NULL)&&rc==200
    &&WinHttpReadData(q,response,sizeof response-1,&n)&&n>=2&&n<=9&&response[0]=='P'){
   int value=0;
   for(D i=1;i<n;i++){
    if(response[i]<'0'||response[i]>'9'){value=-1;break;}
    value=value*10+response[i]-'0';
   }
   if(value>=0){delay=value!=ack?0:250;ack=value;}
  }else ack=0;
  if(q)WinHttpCloseHandle(q);
 }
 return 0;
}
static H session,conn;
static int post(W*host){
 if(!session){
  session=WinHttpOpen(L("EidoAnalyser/1"),1,NULL,NULL,0);if(!session)return 0;
  WinHttpSetTimeouts(session,3500,3500,3500,5500);
 }
 if(!conn)conn=WinHttpConnect(session,host,443,0);
 if(!conn)return 0;
 H req=WinHttpOpenRequest(conn,L("POST"),L("/api/live-v1"),NULL,NULL,NULL,0x00800000);
 if(!req)return 0;
 D disabled=7,len=(D)strlen(body),codeHTTP=0,size=4,total=0,n;
 int ok=0;heldMs=replyCount=0;
 if(WinHttpSetOption(req,63,&disabled,4)&&WinHttpSendRequest(req,viewerHeader,(D)-1,body,len,len,0)&&WinHttpReceiveResponse(req,NULL)
  &&WinHttpQueryHeaders(req,19|0x20000000,NULL,&codeHTTP,&size,NULL)&&codeHTTP==200){
   size=4;acknowledged=0;probeSupport=0;
   WinHttpQueryHeaders(req,65535|0x20000000,L("X-Eido-Ack"),&acknowledged,&size,NULL);
   size=4;WinHttpQueryHeaders(req,65535|0x20000000,L("X-Eido-Probes"),&probeSupport,&size,NULL);
   size=sizeof heldMs;
   if(!WinHttpQueryHeaders(req,65535|0x20000000,L("X-Eido-Held"),&heldMs,&size,NULL)||heldMs>2500)heldMs=0;
   size=sizeof replyCount;
   if(!WinHttpQueryHeaders(req,65535|0x20000000,L("X-Eido-Count"),&replyCount,&size,NULL)||replyCount>33)replyCount=0;
   while(total<sizeof(in)-1&&WinHttpReadData(req,in+total,sizeof(in)-1-total,&n)){
    if(!n){in[total]=0;ok=1;break;}total+=n;
   }
 }
 WinHttpCloseHandle(req);return ok;
}
static void disconnect(void){
 if(conn)WinHttpCloseHandle(conn);
 if(session)WinHttpCloseHandle(session);
 session=conn=NULL;
}
static D worker(H unused){
 int wait=-1,last=-1,delay=500;
 U sent=0,nextProbe=0,validUntil=0;
 I frequency=0,probeStart=0;
 QueryPerformanceFrequency(&frequency);
 for(;;){
  WaitForSingleObject(wake,(D)wait);
  enter();int g=generation,m=mode,r=revision;
  if(retire[0]){
   sprintf(body,"X%s:0",retire);memset(retire,0,sizeof retire);
   leave();
   prepareHeaders(0);
   int closed=unused?0:post(SERVER)&&!strcmp(in,"CLOSED");
   enter();retiring=closed?0:-1;leave();
   PostMessageA(notificationWindow,0x8005,0,0);
   last=-1;wait=0;continue;
  }
  if(g!=last){sent=nextProbe=validUntil=0;seq=0;last=g;delay=500;prepareHeaders(m==2);}
  if(!m){leave();disconnect();wait=-1;continue;}
  if(m==1){memcpy(&copyNet,&outbound,sizeof copyNet);sprintf(body,"H%s:%d:",secret,r);}
  else sprintf(body,"R%s:%d",code,seq);
  leave();
  if(m==1){int n=encode(&copyNet);memcpy(body+strlen(body),out,n+1);}
  U startTime=GetTickCount64();
  viewerHeader[headerEnd]=0;
  if(m==2&&startTime>=nextProbe){
   memcpy(viewerHeader+headerEnd,L("X-Eido-Probe: 1\r\n"),sizeof(L"X-Eido-Probe: 1\r\n"));
   sent=startTime;nextProbe=startTime+15000;
   if(!QueryPerformanceCounter(&probeStart))probeStart=0;
  }
  int ok=post(SERVER),ms=(int)(GetTickCount64()-startTime),state=0,changed=0,next=seq;
  I probeEnd=0;
  if(m==2&&sent&&ok&&acknowledged==1)QueryPerformanceCounter(&probeEnd);
  if(ok&&m==1&&hexok(in)){enter();if(g==generation&&!strcmp(code,in))state=1;leave();}
  if(ok&&m==2){
   if(!strcmp(in,"WAIT"))state=2;
   else if(seq&&!strcmp(in,"SAME"))state=1;
   else if(*in=='D'){
    char*p=in+1;next=0;
    while(*p>='0'&&*p<='9'&&next<100000000)next=next*10+*p++-'0';
    if(next>0&&next>=seq&&*p==':'&&decode(p+1,&copyNet)){changed=1;state=1;}
   }
  }
  enter();
  if(g==generation){
   int enable=m==1&&state==1&&probeSupport==1;
   if(enable!=probeEnabled){probeEnabled=enable;if(probeWake)SetEvent(probeWake);}
   U endTime=GetTickCount64();
   if(m==2&&state==1&&sent&&acknowledged==1&&endTime-sent<10000){
    peerMs=(int)(endTime-sent);
    if(frequency>0&&probeStart>0&&probeEnd>probeStart)
     peerMs=(int)(((probeEnd-probeStart)*1000+frequency/2)/frequency);
    if(!peerMs)peerMs=1;
    validUntil=endTime+30000;sent=0;
   }
   if(state!=1||endTime>=validUntil)peerMs=0;
   if(state!=1)sent=0;
   if(state==1)lastReply=endTime;
   status=state;latency=ms>(int)heldMs?ms-(int)heldMs:0;connections=state==1?(int)replyCount:0;
   if(changed){seq=next;memcpy(&received,&copyNet,sizeof received);seen++;}
  }
  leave();
  if(changed)PostMessageA(notificationWindow,0x8005,0,0);
  if(state!=1)seq=0;
  if(!state)disconnect();
  wait=retry(&delay,state,m==1);
  if(state==1&&m==2){
   // Long polls return on change. On an older relay poll fastest during a hunt.
   int activeRun=copyNet.count&&!copyNet.runs[copyNet.count-1].exit;
   wait=clientDelay(heldMs,changed,activeRun);
  }
  // Coalesce host changes during outages without skipping backoff.
  if(!state&&m==1){
   U until=GetTickCount64()+wait;
   for(;;){
    U now=GetTickCount64();if(now>=until)break;
    WaitForSingleObject(wake,(D)(until-now));
    enter();int changedSession=g!=generation;leave();
    if(changedSession)break;
   }
   wait=0;
  }
 }
 return 0;
}
