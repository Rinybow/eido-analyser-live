static H hexBox;
static int colorsOpen,tintChoice=WATER,pickerDrag=-1,syncHex,invalidHex;
static void loadColors(void){
 D data[COLOR_COUNT],size=sizeof data;
 if(RegGetValueA(USERKEY,PREFKEY,"TimingColors",8,NULL,data,&size)||size!=sizeof data)return;
 for(int i=0;i<COLOR_COUNT;i++)if(data[i]>0xffffff)return;
 memcpy(tints,data,size);
}
static void saveColors(void){
 if(RegSetKeyValueA(USERKEY,PREFKEY,"TimingColors",3,tints,sizeof tints))persistError=1;
}
static void refreshHex(void){
 D c=tints[tintChoice];char text[16];
 sprintf(text,"#%02X%02X%02X",c&255,c>>8&255,c>>16);
 syncHex=1;SetWindowTextA(hexBox,text);syncHex=invalidHex=0;
}
static void paintSpectrum(H dc){
 static D pixels[FIELD_W*FIELD_H];
 static int built;
 if(!built){
  for(int y=0;y<FIELD_H;y++)for(int x=0;x<FIELD_W;x++){
   D c=spectrum(x,y,0);
   pixels[y*FIELD_W+x]=(c&255)<<16|(c&0xff00)|(c>>16);
  }
  built=1;
 }
 D header[11]={40,FIELD_W,(D)-FIELD_H,0x200001,0};
 SetDIBitsToDevice(dc,FIELD_X,FIELD_Y,FIELD_W,FIELD_H,0,0,0,FIELD_H,pixels,header,0);
 for(int y=0;y<FIELD_H;y++)rect(dc,GRAY_X,FIELD_Y+y,GRAY_W,1,spectrum(0,y,1));
}
static void paintColors(H dc){
 char*names[]={"Eidolon","Run",T("Temps restant","Countdown"),"Water","Capshot",T("Temps des limbs","Limb splits"),"Last Limb",T("Autel","Shrine")};
 roundBox(dc,436,91,670,466,SURFACE,EDGE);
 label(dc,456,106,medium,WHITE,T("Couleurs de l'overlay","Overlay colors"));
 for(int i=0;i<COLOR_COUNT;i++){
  int x=456+i%4*158,y=150+i/4*54;
  roundBox(dc,x,y,150,44,PANEL,i==tintChoice?OK:EDGE);
  roundBox(dc,x+9,y+12,20,20,tints[i],DIM);
  label(dc,x+35,y+12,tiny,WHITE,names[i]);
 }
 D c=tints[tintChoice];
 paintSpectrum(dc);
 roundBox(dc,644,412,60,42,c,DIM);
 label(dc,456,423,font,DIM,"HEX");
 roundBox(dc,510,412,120,42,0x1d1410,invalidHex?GOLD:EDGE);
 label(dc,720,423,font,invalidHex?GOLD:DIM,invalidHex?T("Format attendu  #RRGGBB","Enter #RRGGBB"):T("Aperçu en direct","Live preview"));
}
static void pickColor(int x,int y){
 x-=FIELD_X;y-=FIELD_Y;
 if(x<0)x=0;
 if(x>=FIELD_W)x=FIELD_W-1;
 if(y<0)y=0;
 if(y>=FIELD_H)y=FIELD_H-1;
 tints[tintChoice]=spectrum(x,y,pickerDrag);
 refreshHex();redraw();
}
static void colorPress(int x,int y){
 if(x>=456&&x<1088&&y>=150&&y<258&&(x-456)%158<150&&(y-150)%54<44){
  tintChoice=(y-150)/54*4+(x-456)/158;refreshHex();redraw();
 }
 if(y<FIELD_Y||y>=FIELD_Y+FIELD_H)return;
 if(x>=FIELD_X&&x<FIELD_X+FIELD_W)pickerDrag=0;
 else if(x>=GRAY_X&&x<GRAY_X+GRAY_W)pickerDrag=1;
 else return;
 SetCapture(win);pickColor(x,y);
}
