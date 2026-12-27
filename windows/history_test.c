#include "api.h"
#include "../timing.h"
#include "history.h"
#include "version.h"
int main(void){
 SavedRun r={0};
 if(!parseSaved(CSV_V10 "\r\nTeralyst,Capture,5,-12,4,0,,,-14,,5000\r\n",&r))return 1;
 if(r.time[0][1]!=-12||r.time[0][3]!=0||r.time[0][6]!=-14||savedTime(&r)!=NONE)return 2;
 if(!parseSaved(CSV_V12 "\nTeralyst,Capture,5,-12,4,0,,,-14,,5000,4500\n",&r)||savedTime(&r)!=4500)return 3;
 if(!parseSaved(CSV_CURRENT "\r\nTeralyst,Capture,5,-12,4,0,,,-14,444000,500000,,81000,\r\n"
    "Gantulyst,Capture,6,12,4,5,6,7,8,444000,500000,,242272,10473\r\n"
    "Hydrolyst,Capture,7,12,4,5,6,7,8,444000,500000,,402000,-14\r\n",&r))return 4;
 if(savedKind(&r)!=3||savedTime(&r)!=444000||r.time[2][SHRINE_MS]!=-14)return 5;
 if(parseSaved(CSV_V10 "\nTeralyst,Capture,=x,1,1,1,1,1,1,1,1",&r)||
    parseSaved(CSV_V10 "\nTeralyst,Capture,99999999999,1,1,1,1,1,1,1,1",&r)||
    parseSaved(CSV_V10 "\nHydrolyst,Capture,1,1,1,1,1,1,1,1,1",&r))return 6;
 RunGroup g={0};groupRun(&g,NONE);groupRun(&g,123);groupRun(&g,321);
 if(g.count!=3||g.timed!=2||g.average!=222||g.best!=123)return 7;
 char tag[32],hash[65];
 if(releaseInfo("{\"tag_name\":\"v0.15.0\",\"tag_name\":\"v0.15.0\"}",tag,hash)!=-2)return 8;
 if(releaseInfo("{\"tag_name\":\"v0.15.0\",\"body\":\"EXE-SHA256=deadbeef\"}",tag,hash)!=1||*hash)return 9;
 if(releaseInfo("{\"tag_name\":\"v0.15.0\",\"body\":\"EXE-SHA256=0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0\"}",tag,hash)!=-2)return 10;
 return 0;
}
