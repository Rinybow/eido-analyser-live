// Only subclass our own buttons. No global pointer or keyboard hooks.
static H originals[64];
static int hot,amount[64],slide[64];
static int toggleValue(int i){
 switch(i){
 case 5:return autoHud;
 case 13:return locked;
 case 19:return showClock;
 case 23:return autoNight;
 case 24:return toTray;
 case 25:return diagnostics;
 case 28:return autoCheck;
 case 37:return saveRuns;
 case 38:return standby;
 case 40:return showLast;
 case 41:return showShrine;
 default:return -1;
 }
}
static char *toggleLabel(int id){
 switch(id){
 case 5:return T("Overlay auto","Auto overlay");
 case 13:return T("Verrouiller","Lock position");
 case 19:return T("Temps avant jour","Dawn timer");
 case 28:return T("Au démarrage","On startup");
 case 37:return T("Sauvegarde","Save runs");
 case 38:return T("Avant la chasse","Before hunt");
 case 40:return "Last Limb";
 case 41:return T("Temps d'autel","Shrine time");
 default:return toggleValue(id)?T("Activé","On"):T("Désactivé","Off");
 }
}
static void syncSwitches(void){
 for(int i=1;i<=LAST_BUTTON;i++)slide[i]=toggleValue(i)>0?12:0;
}
static I hoverProc(H w,D msg,U wp,I lp){
 if(msg==20)return 1; // owner draw covers the entire client area
 int i=1;while(i<=LAST_BUTTON&&buttons[i]!=w)i++;
 if(i>LAST_BUTTON||!originals[i])return DefWindowProcA(w,msg,wp,lp);
 if(msg==512&&hot!=i){
  struct {D size,flags;H child;D time;} track={sizeof track,2,w,0};
  if(TrackMouseEvent(&track)){hot=i;SetTimer(win,5,550,NULL);SetTimer(win,2,20,NULL);}
 }else if((msg==675||(msg==24&&!wp))&&hot==i){hot=0;tip=0;KillTimer(win,5);InvalidateRect(win,NULL,0);SetTimer(win,2,20,NULL);}
 return CallWindowProcA(originals[i],w,msg,wp,lp);
}
static void animate(void){
 int moving=0;
 if(transition){
  transition--;moving=1;
  for(int nav=HOME;nav<=NOTES;nav++)InvalidateRect(buttons[nav],NULL,0);
  InvalidateRect(buttons[30],NULL,0);
 }
 for(int i=1;i<=LAST_BUTTON;i++){
  int goal=i==hot?6:0;
  int target=toggleValue(i)>0?12:0;
  if(slide[i]!=target){
   slide[i]+=slide[i]<target?2:-2;
   moving=1;InvalidateRect(buttons[i],NULL,0);
  }
  if(amount[i]!=goal){
   amount[i]+=amount[i]<goal?1:-1;moving=1;
   InvalidateRect(buttons[i],NULL,0);
  }
 }
 if(!moving)KillTimer(win,2);
}
static D mix(D a,D b,D n){
 D out=0;
 for(int i=0;i<24;i+=8)out|=((((a>>i)&255)*(12-n)+((b>>i)&255)*n)/12)<<i;
 return out;
}
static void symbol(H dc,int id,int x,int y,D c){
 if(id==34){
  for(int i=-5;i<=5;i++){rect(dc,x+i,y+i,2,2,c);rect(dc,x+i,y-i,2,2,c);}
 }else if(id==33)rect(dc,x-6,y,13,2,c);
 else if(id==18){
  for(int i=-1;i<=1;i++){rect(dc,x-7,y+5*i,15,1,c);rect(dc,x-1+4*i,y-2+5*i,3,5,c);}
 }else if(id==30){
  for(int i=0;i<8;i++){int a=i<4?i:7-i;rect(dc,x-6+a,y+i,13-a*2,1,c);}
  rect(dc,x-6,y-5,13,5,c);rect(dc,x-2,y-2,5,5,BASE);
 }else if(id==5){
  rect(dc,x-7,y-5,15,10,c);rect(dc,x-6,y-4,13,8,PANEL);rect(dc,x-3,y+6,7,1,c);
 }
}
static void backdrop(H dc,int width,int height){
 rect(dc,0,0,width,height,BASE);
 if(theme==10)return;
 int h=height<330?height:330;
 for(int i=0;i<32;i++){
  int y=i*h/32;
  D c=mix(BASE,SURFACE,(31-i)*8/31);
  rect(dc,0,y,width,(i+1)*h/32-y,c);
 }
}
// Native Windows glyphs. Labels remain available to assistive technology.
static void glyph(H dc,W code,int x,int y,D ink){
 W text[]={code,0};
 int bounds[]={x-10,y-10,x+10,y+10};
 H before=SelectObject(dc,iconFont);
 D prev=SetTextColor(dc,ink);
 DrawTextW(dc,text,1,bounds,1|4|32);
 SetTextColor(dc,prev);SelectObject(dc,before);
}
static W actionIcon(int id){
 switch(id){
 case MINI:return minimal?0xe740:0xe73f;
 case COPY_IMAGE:return 0xe8c8;
 case DEMO:return 0xe768;
 case 2:return 0xe710;
 case 3:return 0xe72a;
 case 4:return joining?0xe711:0xe8bb;
 case 6:return 0xe774;
 case 8:return 0xe7c2;
 case 11:return 0xe893;
 case 12:return 0xe706;
 case 14:return 0xe8c8;
 case 15:return 0xe77f;
 case 16:case 22:case 45:return 0xe72c;
 case 17:return compact?0xe9d2:0xe70e;
 case 20:return 0xe81d;
 case 21:return 0xe73e;
 case 26:return 0xe895;
 case 27:return summary?0xe72b:0xe9d2;
 case 29:case 49:return 0xe896;
 case 32:case 43:return 0xe72b;
 case 35:case 36:return 0xe8b7;
 case 39:return 0xe8a3;
 case 42:return 0xe81c;
 case 44:return 0xe72a;
 case 46:return 0xe790;
 case 47:case 48:return 0xe7a7;
 default:return 0;
 }
}
