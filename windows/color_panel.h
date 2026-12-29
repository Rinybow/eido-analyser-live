static H hexBox;
static int colorsOpen,tintChoice=WATER,dragChannel=-1,syncHex,invalidHex;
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
 roundBox(dc,456,271,168,122,c,EDGE);
 for(int i=0;i<3;i++){
  int y=284+41*i,v=(c>>(i*8))&255;
  char value[8];sprintf(value,"%d",v);
  label(dc,648,y-10,font,WHITE,i==0?"R":i==1?T("V","G"):"B");
  roundBox(dc,680,y-4,350,9,BASE,EDGE);
  D channel=255u<<(8*i);
  if(v)rect(dc,681,y-3,348*v/255,7,channel|0x505050);
  roundBox(dc,674+349*v/255,y-7,14,15,WHITE,EDGE);
  label(dc,1045,y-10,font,WHITE,value);
 }
 label(dc,456,423,font,DIM,"HEX");
 roundBox(dc,510,412,120,42,0x1d1410,invalidHex?GOLD:EDGE);
 label(dc,648,423,font,invalidHex?GOLD:DIM,invalidHex?T("Format attendu  #RRGGBB","Enter #RRGGBB"):T("Aperçu en direct","Live preview"));
}
static void slideColor(int x){
 int v=x<=680?0:x>=1029?255:((x-680)*255+174)/349;
 int shift=8*dragChannel;
 tints[tintChoice]=(tints[tintChoice]&~(255u<<shift))|((D)v<<shift);
 refreshHex();redraw();
}
static void colorPress(int x,int y){
 if(x>=456&&x<1088&&y>=150&&y<258&&(x-456)%158<150&&(y-150)%54<44){
  tintChoice=(y-150)/54*4+(x-456)/158;refreshHex();redraw();
 }
 for(int i=0;i<3;i++)if(x>=671&&x<=1038&&y>=270+41*i&&y<=298+41*i){
  dragChannel=i;SetCapture(win);slideColor(x);break;
 }
}
