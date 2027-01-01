#include "api.h"
#include "../timing.h"
#include "net.h"
#include "version.h"
int main(void){
 if(syncState(0,1,1)||syncState(2,1,7999)!=1||syncState(1,1,8000)!=2||syncState(2,2,0)!=3)return 83;
 static History night;
 night.count=3;
 for(int k=0;k<3;k++){
  Run*r=night.runs+k;r->start=r->enc=1;r->exit=500;
  r->boss[0].result=k==0?2:1;r->boss[0].end=100-k;
 }
 Summary check=summarize(&night);
 if(podium(&night,2,0)!=1||podium(&night,1,0)!=2||podium(&night,0,0))return 87;
 if(check.kills!=1||check.winner!=2)return 84;
 Run*trio=night.runs+1;
 for(int k=0;k<3;k++){
  trio->boss[k].spawn=10+100*k;trio->boss[k].result=1;trio->boss[k].end=100+100*k;
  trio->boss[k].points[k?5:3]=90+100*k;
 }
 if(summarize(&night).winner!=1)return 85;
 trio->boss[2].result=2;
 if(summarize(&night).winner!=2)return 86;
 Run example={0};
 if(runMedian(&example)!=NONE)return 80;
 example.boss[0].points[0]=100;
 example.boss[0].points[1]=100+LIMB_INTERVAL_MS-12;
 example.boss[0].points[2]=100+2*LIMB_INTERVAL_MS+4;
 if(runMedian(&example)!=2)return 81;
 example.boss[1].points[0]=50000;example.boss[1].points[1]=50000+LIMB_INTERVAL_MS;
 if(runMedian(&example)!=0)return 82;
 reset();
 History a={0},b={0};
 a.count=16;
 for(int i=0;i<16;i++){
  a.runs[i].enc=10000+i;
  a.runs[i].boss[2].points[4]=1999999999;
 }
 if(encode(&a)>9000||!decode(out,&b)||b.count!=16||b.runs[15].boss[2].points[4]!=1999999999)return 1;
 if(decode("1,2,3;",&b)||decode("abc",&b)||decode("2000000000,",&b))return 2;
 if(clientDelay(1800,0,1)!=25||clientDelay(0,1,1)!=25||
    clientDelay(0,0,1)!=150||clientDelay(0,0,0)!=450)return 19;
 int delay=500;
 for(int i=0;i<8;i++)if(retry(&delay,0,0)!=(i<4?500<<i:8000))return 3;
 if(retry(&delay,1,0)!=450||delay!=500||retry(&delay,2,0)!=1500)return 4;
 if(summarize(&hist).best!=NONE)return 5;
 hist.count=4;
 for(int i=0;i<4;i++){
  Run*r=hist.runs+i;
  r->enc=i?9000000+i*500000:100;
  for(int j=0;j<3;j++){r->boss[j].result=1;r->boss[j].points[j?5:3]=1;}
  r->boss[2].end=r->enc+450000+i*1000;
 }
 History single={.count=1};single.runs[0]=hist.runs[2];
 Summary once=summarize(&single);
 if(firstRun(&single)!=0||once.attempts!=1||once.full!=1||once.best!=once.average||once.best!=467000)return 10;
 hist.runs[3].boss[2].result=2;
 Summary s=summarize(&hist);
 if(s.attempts!=3||s.full!=2||s.caps[0]!=3||s.caps[2]!=2||s.best!=466000||s.average!=466500)return 6;
 Run sample={.start=10000};
 if(lastLimbTime(&sample,0)!=NONE||shrineTime(&sample,0)!=NONE||shrineTime(&sample,1)!=NONE)return 11;
 sample.boss[0].points[3]=89912;sample.boss[0].end=138011;
 sample.boss[1].shrine=163484;sample.boss[1].points[5]=252272;
 sample.boss[1].end=300371;sample.boss[2].shrine=315357;
 if(lastLimbTime(&sample,0)!=79912||lastLimbTime(&sample,1)!=242272||
    shrineTime(&sample,1)!=10473||shrineTime(&sample,2)!=-14)return 12;
 char tag[32],hash[65];
 if(compareTag("v0.17.0-beta")!=-1||compareTag("v0.16.0")!=-1)return 71;
 if(compareTag("v0.18.0-beta")!=1||compareTag("v0.10.0-beta")!=-1||compareTag(VERSION)!=0||compareTag("v0.5.0")!=-1)return 7;
 if(compareTag("v1.0.0/..")!=-2||compareTag("v1..0")!=-2)return 8;
 if(releaseInfo("{\"tag_name\":\"v0.18.0-beta\",\"body\":\"EXE-SHA256=0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef\"}",tag,hash)!=1||strlen(hash)!=64)return 9;
 reset();
 // No hunt, no run. Repeat with split lines and duplicate gate notifications.
 for(int i=1;i<=8;i++){
  char visits[1300];int base=i*140;
  int len=sprintf(visits,
   "%d.000 Script [Info]: EidolonMP.lua: EIDOLONMP: Finalize Eidolon transition\n"
   "%d.001 Script [Info]: TeralystEncounter.lua: Starting Teralyst Encounter\n"
   "%d.010 Script [Info]: EIDOLONMP: Start streaming to layer 0,\n"
   "%d.020 Script [Info]: EndOfMatch.lua: Mission Succeeded\n"
   "%d.000 Script [Info]: TeralystEncounter.lua: Starting Teralyst Encounter\n"
   "%d.001 Script [Info]: TeralystEncounter.lua: Teralyst spawned\n"
   "%d.002 Script [Info]: TeralystAvatarScript.lua: Weakpoint Destroyed\n"
   "%d.000 Script [Info]: TeralystAvatarScript.lua: Teralyst Captured\n"
   "%d.000 Script [Info]: EIDOLONMP: Start streaming to layer 0,\n"
   "%d.000 Script [Info]: EndOfMatch.lua: Mission Succeeded\n"
   "%d.001 Script [Info]: EndOfMatch.lua: Mission Succeeded\n",
   base,base,base,base,base+1,base+1,base+1,base+100,base+106,base+110,base+110);
  for(int n=0;n<len;n++)feed(visits+n,1);
  if(active||hist.count!=i||teraTime(hist.runs+i-1)!=99000||extractionTime(hist.runs+i-1)!=109000)return 13;
 }
 encode(&hist);
 if(!decode(out,&b)||b.count!=8)return 14;
 Summary teras=summarize(&b);
 if(teras.full||teras.teras!=8||teras.teraBest!=99000||teras.teraAverage!=99000||teras.attempts!=8)return 15;
 char missing[]="1400.000 Script [Info]: TeralystEncounter.lua: Starting Teralyst Encounter\n"
  "1401.000 Script [Info]: TeralystEncounter.lua: Teralyst spawned\n"
  "1402.000 Script [Info]: EIDOLONMP: Start streaming to layer 0,\n"
  "1403.000 Script [Info]: EidolonMP.lua: EIDOLONMP: Finalize Eidolon transition\n";
 feed(missing,sizeof missing-1);
 if(active||hist.count!=9||!hist.runs[8].exit||extractionTime(hist.runs+8)!=NONE)return 16;
 return 0;
}
