// COLORREF stores red in the low byte. Keep this order stable on disk.
enum { TITLE, RUN_NO, CLOCK_TEXT, WATER, CAPSHOT, SPLIT, LAST, SHRINE, COLOR_COUNT };
#define INITIAL_TINTS {0xffffff,0xffffff,0xffffff,0x9de6ff,0x9de6ff,0xffffff,0x9de6ff,0x9de6ff}
static D tints[COLOR_COUNT]=INITIAL_TINTS;
static int shrineLeft;
static int tintIndex(int x,int y){
 if(y<29)return x<149?TITLE:x<255?RUN_NO:CLOCK_TEXT;
 if(y<53)return x<185?WATER:CAPSHOT;
 if(y<79)return SPLIT;
 return shrineLeft||x>=185?SHRINE:LAST;
}
static int readHex(char*s,D*out){
 if(*s=='#')s++;
 D value=0;
 for(int i=0;i<6;i++){
  int c=s[i];
  if(c>='0'&&c<='9')c-='0';
  else if((c|32)>='a'&&(c|32)<='f')c=(c|32)-'a'+10;
  else return 0;
  value|=(D)c<<((i/2)*8+(i%2?0:4));
 }
 if(s[6])return 0;
 *out=value;return 1;
}
