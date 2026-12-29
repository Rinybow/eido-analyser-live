// Only subclass our own buttons. No global pointer or keyboard hooks.
static H originals[50];
static int hot,amount[50],slide[50];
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
 for(int i=1;i<=49;i++)slide[i]=toggleValue(i)>0?12:0;
}
static I hoverProc(H w,D msg,U wp,I lp){
 int i=1;while(i<=49&&buttons[i]!=w)i++;
 if(i>49||!originals[i])return DefWindowProcA(w,msg,wp,lp);
 if(msg==512&&hot!=i){
  struct {D size,flags;H child;D time;} track={sizeof track,2,w,0};
  if(TrackMouseEvent(&track)){hot=i;SetTimer(win,2,20,NULL);}
 }else if((msg==675||(msg==24&&!wp))&&hot==i){hot=0;SetTimer(win,2,20,NULL);}
 return CallWindowProcA(originals[i],w,msg,wp,lp);
}
static void animate(void){
 int moving=0;
 for(int i=1;i<=49;i++){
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
