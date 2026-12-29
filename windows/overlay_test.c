#include <string.h>
typedef unsigned D;
#define OK 0xc3e457u
#define WHITE 0xf9f6f1u
#include "mask.h"
int main(void){
 static D pixels[HW*HH];
 const int center=HW*17+10;
 pixels[center]=0xffffff;
 compose(pixels);
 for(int i=0;i<HW*HH;i++){
  int x=i%HW,y=i/HW;
  if((x<9||x>11||y<16||y>18)&&pixels[i])return 1;
 }
 if(pixels[center]!=0xffffffffu)return 2;
 int bottom=HW*35+10;
 memset(pixels,0,sizeof pixels);pixels[bottom]=0xffffff;
 compose(pixels);
 if(pixels[bottom]!=0xffffe69du)return 3;
 if(pixels[bottom+1]>>24!=235)return 4;
 static D dest[HW*HH*2];
 pixels[0]=0xffffffffu;pixels[HW*HH-1]=0xffabcdef;
 for(int k=0;k<4;k++){
  int w=HW*scales[k]/100,h=HH*scales[k]/100;
  dest[w*h]=123;
  resizeHud(dest,pixels,w,h);
  if(dest[0]!=pixels[0]||dest[w*h-1]!=pixels[HW*HH-1]||dest[w*h]!=123)return 5;
  if(!k&&memcmp(dest,pixels,sizeof pixels))return 6;
 }
 D tint=0;
 if(!readHex("#00bAfE",&tint)||tint!=0xfeba00||readHex("FF00XX",&tint)||readHex("#123",&tint)||readHex("abcdef0",&tint))return 7;
 if(tintIndex(205,34)!=CAPSHOT||tintIndex(6,82)!=LAST||tintIndex(20,60)!=SPLIT)return 8;
 shrineLeft=1;if(tintIndex(6,82)!=SHRINE)return 9;
 tints[WATER]=tint;memset(pixels,0,sizeof pixels);pixels[bottom]=0xffffff;
 compose(pixels);if(pixels[bottom]!=0xff00bafe)return 10;
 killBadge=1;memset(pixels,0,sizeof pixels);pixels[HW*14+155]=0xffffff;
 compose(pixels);if(pixels[HW*14+155]!=0xffff7952)return 11;
 if(spectrum(0,68,0)!=255||spectrum(188,68,0)!=0xff00||spectrum(376,68,0)!=0xff0000)return 12;
 if(spectrum(94,0,0)!=0xffffff||spectrum(282,136,0)!=0||spectrum(0,68,1)!=0x7f7f7f)return 13;
 return 0;
}
