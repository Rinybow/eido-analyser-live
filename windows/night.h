static int complete(Run*r){
 for(int i=0;i<3;i++)if(r->boss[i].result!=1||!r->boss[i].points[i?5:3])return 0;
 return 1;
}
// A daylight gap exceeds a full night. Never mix runs across a log reset.
static int firstRun(History*h){
 int last=h->count-1,i=last;
 while(i>0&&h->runs[i-1].enc<=h->runs[i].enc&&h->runs[last].enc-h->runs[i-1].enc<CETUS_NIGHT_MS)i--;
 return i<0?0:i;
}
typedef struct {int winner,kills,attempts,full,teras,teraBest,teraAverage,caps[3],average,best;} Summary;
static Summary summarize(History*h){
 Summary s={.winner=-1,.best=NONE,.average=NONE,.teraBest=NONE,.teraAverage=NONE};
 int timedTeras=0;
 long long sum=0,teraSum=0;
 for(int i=firstRun(h);i<h->count;i++){
  Run*r=h->runs+i;
  s.attempts++;
  for(int j=0;j<3;j++)s.kills+=r->boss[j].result==2;
  for(int j=0;j<3;j++)s.caps[j]+=r->boss[j].result==1;
  if(teraOnly(r)){
   int t=teraTime(r);
   s.teras++;
   if(t!=NONE){timedTeras++;teraSum+=t;if(s.teraBest==NONE||t<s.teraBest){s.teraBest=t;if(!s.full)s.winner=i;}}
   continue;
  }
  int t=realtime(r);
  if(!complete(r)||t<=0)continue;
  if(s.best==NONE||t<s.best){s.best=t;s.winner=i;}
  sum+=t;s.full++;
 }
 if(timedTeras)s.teraAverage=(int)((teraSum+timedTeras/2)/timedTeras);
 if(s.full)s.average=(int)((sum+s.full/2)/s.full);
 return s;
}
static int clientDelay(int heldMs,int newRevision,int activeRun){
 // Immediately renew a completed long poll, with a floor against request loops.
 if(heldMs||newRevision)return 25;
 return activeRun?150:450;
}
static int retry(int *delay,int state,int hostingMode){
 if(state){*delay=500;return hostingMode?4000:state==2?1500:450;}
 int wait=*delay;
 if(wait<8000)*delay*=2;
 return wait;
}

// Exclude water, which measures spawn to first break, not a limb interval.
static int runMedian(Run*r){
 int values[13],count=0;
 for(int j=0;j<3;j++)for(int k=1;k<(j?6:4);k++){
  int value=limb(&r->boss[j],k);
  if(value==NONE)continue;
  int i=count++;
  while(i&&values[i-1]>value){values[i]=values[i-1];i--;}
  values[i]=value;
 }
 if(!count)return NONE;
 return (int)(((long long)values[(count-1)/2]+values[count/2])/2);
}

// Compare like-for-like: completed tricaps, or Teralyst-only nights.
static int rankedTime(Run*r,int trios){
 int ms=trios?(complete(r)?realtime(r):NONE):teraTime(r);
 return ms>0?ms:NONE;
}
static int podium(History*h,int i,int trios){
 int t=rankedTime(h->runs+i,trios),place=1;
 if(t==NONE)return 0;
 for(int k=firstRun(h);k<h->count;k++){
  int other=rankedTime(h->runs+k,trios);
  if(other!=NONE&&(other<t||(other==t&&k<i)))place++;
 }
 return place<=3?place:0;
}
static int splitValue(Run*r,int j,int k){
 Boss*b=&r->boss[j];
 if(k==0)return water(b);
 if(k==6)return cap(b,j,1);
 if(k==7)return lastLimbTime(r,j);
 if(k==8)return shrineTime(r,j);
 return limb(b,k);
}
static int fastestSplit(History*h,Run*r,int j,int k){
 if(r->boss[j].result!=1)return 0;
 int v=splitValue(r,j,k),others=0;
 if(v==NONE)return 0;
 for(int n=firstRun(h);n<h->count;n++){
  Run*other=h->runs+n;
  if(r==other||other->boss[j].result!=1)continue;
  int t=splitValue(other,j,k);
  if(t==NONE)continue;
  if(t<v)return 0;
  others++;
 }
 return others>0;
}
