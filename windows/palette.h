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

// Six hue sectors, with a white-to-hue-to-black ramp and a neutral strip.
enum { FIELD_W=564, FIELD_H=137, FIELD_X=456, FIELD_Y=264, GRAY_X=1032, GRAY_W=44 };
static D spectrum(int x,int y,int gray){
 int mid=FIELD_H/2;
 if(gray)return (D)(255*(FIELD_H-1-y)/(FIELD_H-1))*0x010101;
 int sector=x/(FIELD_W/6),ramp=x%(FIELD_W/6)*255/(FIELD_W/6);
 int up=sector%2?255-ramp:ramp;
 int rgb[]={255,up,0,  up,255,0,  0,255,up,  0,up,255,  up,0,255,  255,0,up};
 D color=0;
 for(int k=0;k<3;k++){
  int channel=rgb[3*sector+k];
  int shade=y<=mid?255-(255-channel)*y/mid:channel*(2*mid-y)/mid;
  color|=(D)shade<<(8*k);
 }
 return color;
}
