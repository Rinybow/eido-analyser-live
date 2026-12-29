enum { LIST_TOP=145, LIST_HEIGHT=497, ROW_HEIGHT=71, DETAIL_HEIGHT=258 };
static int expanded=-1,runScroll,scrollDrag;
static void resetList(void){expanded=-1;runScroll=scrollDrag=0;}
static int listHeight(void){
 if(expanded<firstRun(&hist)||expanded>=hist.count)expanded=-1;
 return (hist.count-firstRun(&hist))*ROW_HEIGHT+(expanded>=0?DETAIL_HEIGHT:0);
}
static void scrollRuns(int offset){
 int max=listHeight()-LIST_HEIGHT;
 runScroll=offset>max?max:offset;
 if(runScroll<0)runScroll=0;
}
static int thumbHeight(int total){return LIST_HEIGHT*LIST_HEIGHT/total;}
static void trackRuns(int y){
 int total=listHeight();
 if(total<=LIST_HEIGHT)return;
 scrollRuns((y-LIST_TOP-thumbHeight(total)/2)*(total-LIST_HEIGHT)/(LIST_HEIGHT-thumbHeight(total)));
 InvalidateRect(win,NULL,0);
}
static void pressRun(int x,int y){
 if(y<LIST_TOP||y>=LIST_TOP+LIST_HEIGHT||x<24||x>894)return;
 if(x>=875){scrollDrag=1;SetCapture(win);trackRuns(y);return;}
 int top=LIST_TOP-runScroll;
 for(int i=firstRun(&hist);i<hist.count;i++){
  if(y>=top&&y<top+ROW_HEIGHT-6){
   expanded=i==expanded?-1:i;
   int target=(i-firstRun(&hist))*ROW_HEIGHT;
   int bottom=target+ROW_HEIGHT+(expanded>=0?DETAIL_HEIGHT:0);
   scrollRuns(target<runScroll?target:bottom>runScroll+LIST_HEIGHT?bottom-LIST_HEIGHT:runScroll);
   InvalidateRect(win,NULL,0);return;
  }
  top+=ROW_HEIGHT+(expanded==i?DETAIL_HEIGHT:0);
 }
}
static void goldStar(H dc,int x,int y){
 int points[]={0,-10,3,-3,10,-3,5,2,6,9,0,5,-6,9,-5,2,-10,-3,-3,-3};
 for(int i=0;i<20;i+=2){points[i]+=x;points[i+1]+=y;}
 H brush=CreateSolidBrush(GOLD),pen=CreatePen(0,1,GOLD);
 H oldBrush=SelectObject(dc,brush),oldPen=SelectObject(dc,pen);
 Polygon(dc,points,10);
 SelectObject(dc,oldPen);SelectObject(dc,oldBrush);DeleteObject(pen);DeleteObject(brush);
}
static void paintSummary(H dc,int exporting){
 Summary s=summarize(&hist);
 char text[200];
 label(dc,24,12,big,WHITE,T("Bilan de nuit","Night summary"));
 sprintf(text,"%d trio%s   /   %d Tera   /   %d %s",s.full,s.full==1?"":"s",s.teras,s.attempts-s.full-s.teras,T("incomplètes","incomplete"));
 label(dc,302,22,font,OK,text);
 sprintf(text,"Teralyst  %d       Gantulyst  %d       Hydrolyst  %d",s.caps[0],s.caps[1],s.caps[2]);
 label(dc,24,59,font,WHITE,text);
 for(int j=0;j<2;j++){
  if(j&&!s.teras)break;
  sprintf(text,"%s    %s  %s      %s  %s",j?"Tera":"Trio",T("Record","Best"),fmt(j?s.teraBest:s.best),T("Moyenne","Average"),fmt(j?s.teraAverage:s.average));
  label(dc,24+426*j,98,font,j?WHITE:GOLD,text);
 }
 int limit=exporting?LIST_TOP+s.attempts*(ROW_HEIGHT+DETAIL_HEIGHT):LIST_TOP+LIST_HEIGHT;
 int total=exporting?0:listHeight();
 if(exporting){
  int count=s.caps[0]+s.caps[1]+s.caps[2];
  sprintf(text,T("%d captures   /   %d abattus","%d captures   /   %d kills"),count,s.kills);
  label(dc,600,59,font,s.kills?0x5279ff:OK,text);
 }
 else scrollRuns(runScroll);
 if(total>LIST_HEIGHT){
  int h=thumbHeight(total);
  rect(dc,882,LIST_TOP,5,LIST_HEIGHT,EDGE);
  rect(dc,882,LIST_TOP+runScroll*(LIST_HEIGHT-h)/(total-LIST_HEIGHT),5,h,OK);
 }
 int saved=SaveDC(dc);if(!saved)return;
 IntersectClipRect(dc,20,LIST_TOP,875,limit);
 int top=LIST_TOP-(exporting?0:runScroll),first=firstRun(&hist);
 for(int i=first;i<hist.count&&top<limit;i++){
  Run*r=hist.runs+i;
  if(top+ROW_HEIGHT>LIST_TOP){
   roundBox(dc,24,top,848,65,SURFACE,i==s.winner?GOLD:!exporting&&i==expanded?OK:EDGE);
   if(i==s.winner)goldStar(dc,81,top+40);
   for(int j=0;j<3;j++)if(r->boss[j].result==2){
    label(dc,exporting?802:760,top+7,tiny,0x5279ff,T("ABATTU","KILL"));break;
   }
   panelText(dc,42,top+8,"#");sprintf(text,"%d",i-first+1);label(dc,42,top+28,medium,WHITE,text);
   panelText(dc,106,top+8,teraOnly(r)?T("CAPTURE TERA","TERA CAPTURE"):T("TEMPS RÉEL","REAL TIME"));
   label(dc,106,top+28,medium,0xffacbc,fmt(teraOnly(r)?teraTime(r):realtime(r)));
   panelText(dc,330,top+8,T("DERNIÈRE PARTIE","LAST LIMB TIME"));
   label(dc,330,top+28,medium,WHITE,fmt(lastLimbTime(r,teraOnly(r)?0:2)));
   panelText(dc,562,top+8,T("MÉDIANE DES PARTIES","MEDIAN LIMB BREAK TIME"));
   int median=runMedian(r);sprintf(text,"%s%s",fmt(median),median==NONE?"":"s");
   label(dc,562,top+28,medium,OK,text);
   if(!exporting)label(dc,832,top+17,medium,OK,i==expanded?"-":"+");
  }
  if(exporting){
   sprintf(text,"Extraction    %s",fmt(extractionTime(r)));
   label(dc,694,top+34,tiny,DIM,text);
  }
  top+=ROW_HEIGHT;
  if(exporting||i==expanded){paintBosses(dc,r,top);top+=DETAIL_HEIGHT;}
 }
 RestoreDC(dc,saved);
}
