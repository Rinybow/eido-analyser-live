static void stroke(H dc,int x,int y,int u,int v,D c){
 int dx=u-x,dy=v-y,n=dx<0?-dx:dx,m=dy<0?-dy:dy;
 if(n<m)n=m;
 if(n)for(int i=0;i<=n;i++)SetPixelV(dc,x+dx*i/n,y+dy*i/n,c);
}
static void silhouette(H dc,int x,int y,int kind){
 // Asymmetric cannon, shoulder pylons, and forked crown.
 D c=kind==0?OK:kind==1?GOLD:TIMING;
 for(int side=-1;side<=1;side+=2){
  for(int i=0;i<10;i++){
   rect(dc,x+side*(4+i/3)-1,y+5+i,3,2,c);
   rect(dc,x+side*(7+i/4)-1,y-6+i,kind==1?4:2,2,c);
  }
  if(kind)rect(dc,x+side*7-1,y-(kind==1?11:15),3,10,c);
  if(kind==2)stroke(dc,x+side*6,y-10,x+side*11,y-15,c);
 }
 for(int i=0;i<10;i++)rect(dc,x-6+i/2,y-6+i,13-i,1,c);
 rect(dc,x-2,y-11,5,7,c);rect(dc,x-1,y-3,3,3,PANEL);
 if(!kind)rect(dc,x+7,y-3,5,12,c);
}
static void splitText(H dc,Run*r,int j,int k,int x,int y,D ink){
 int best=fastestSplit(&hist,r,j,k);
 if(best)roundBox(dc,x-5,y-2,82,25,mix(PANEL,OK,2),mix(PANEL,OK,5));
 label(dc,x,y,mono,best?OK:ink,fmt(splitValue(r,j,k)));
}
static void trend(H dc,Summary*s){
 int lo=2147483647,hi=0,count=0,first=firstRun(&hist);
 for(int i=first;i<hist.count;i++){
  int v=rankedTime(hist.runs+i,s->full);if(v==NONE)continue;
  if(v<lo)lo=v;
  if(v>hi)hi=v;
  count++;
 }
 roundBox(dc,24,136,848,56,SURFACE,EDGE);
 label(dc,38,144,tiny,WHITE,s->full?T("Régularité · Trios","Consistency · Tricaps"):T("Régularité · Tera","Consistency · Tera"));
 if(count<2){panelText(dc,38,165,T("Deux runs terminées nécessaires","Complete two runs to compare"));return;}
 char sDelta[64];sprintf(sDelta,T("Écart   %s","Range   %s"),fmt(hi-lo));panelText(dc,38,165,sDelta);
 int px=0,py=0,n=0;
 for(int i=first;i<hist.count;i++){
  int v=rankedTime(hist.runs+i,s->full);if(v==NONE)continue;
  int x=268+580*n/(count-1),y=hi==lo?164:148+(int)((long long)(v-lo)*32/(hi-lo));
  if(n)stroke(dc,px,py,x,y,OK);
  roundBox(dc,x-3,y-3,7,7,v==lo?GOLD:OK,BASE);
  px=x;py=y;n++;
 }
}
