enum { LIST_TOP=201, LIST_HEIGHT=441, ROW_HEIGHT=71, DETAIL_HEIGHT=258 };
static int followRow;
static int expanded=-1,runScroll,scrollDrag,foldHeight,closing;
static int rowExtra(int i){return i==expanded?foldHeight:0;}
static void animateRow(void){
 int target=closing?0:DETAIL_HEIGHT;
 foldHeight+=(target-foldHeight)/3;
 if(followRow&&expanded>=0&&!closing){
  int bottom=(expanded-firstRun(&hist)+1)*ROW_HEIGHT+foldHeight;
  if(bottom>runScroll+LIST_HEIGHT)runScroll=bottom-LIST_HEIGHT;
 }

 if(foldHeight<5||foldHeight>DETAIL_HEIGHT-5){
  foldHeight=target;if(closing)expanded=-1;
  closing=0;KillTimer(win,6);
 }
 InvalidateRect(win,NULL,0);
}
static void resetList(void){KillTimer(win,6);expanded=-1;runScroll=scrollDrag=foldHeight=closing=0;}
static int listHeight(void){
 if(expanded<firstRun(&hist)||expanded>=hist.count)expanded=-1;
 return (hist.count-firstRun(&hist))*ROW_HEIGHT+(expanded>=0?foldHeight:0);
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
 if(x>=875){followRow=0;scrollDrag=1;SetCapture(win);trackRuns(y);return;}
 int top=LIST_TOP-runScroll;
 for(int i=firstRun(&hist);i<hist.count;i++){
  if(y>=top&&y<top+ROW_HEIGHT-6){
   followRow=1;closing=i==expanded&&!closing;
   if(i!=expanded)foldHeight=0;
   expanded=i;
   if(hunting){expanded=closing?-1:i;foldHeight=closing?0:DETAIL_HEIGHT;closing=0;KillTimer(win,6);}
   else SetTimer(win,6,16,NULL);
   int target=(i-firstRun(&hist))*ROW_HEIGHT;
   int bottom=target+ROW_HEIGHT+foldHeight;
   runScroll=target<runScroll?target:bottom>runScroll+LIST_HEIGHT?bottom-LIST_HEIGHT:runScroll;
   InvalidateRect(win,NULL,0);return;
  }
  top+=ROW_HEIGHT+rowExtra(i);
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
 trend(dc,&s);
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
   int rank=podium(&hist,i,s.full);
   if(rank==1)goldStar(dc,81,top+40);
   if(rank>1){
    D medal=rank==2?0xead8ca:0x6694dc;
    roundBox(dc,70,top+29,22,22,medal,medal);
    label(dc,77,top+31,tiny,0x141414,rank==2?"2":"3");
   }
   for(int j=0;j<3;j++)if(r->boss[j].result==2){
    label(dc,exporting?802:760,top+7,tiny,0x5279ff,T("ABATTU","KILL"));break;
   }
   panelText(dc,42,top+8,"#");sprintf(text,"%d",i-first+1);label(dc,42,top+28,medium,WHITE,text);
   panelText(dc,106,top+8,teraOnly(r)?T("CAPTURE TERA","TERA CAPTURE"):T("TEMPS RÉEL","REAL TIME"));
   label(dc,106,top+28,medium,TIMING,fmt(teraOnly(r)?teraTime(r):realtime(r)));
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
  if(exporting) {paintBosses(dc,r,top);top+=DETAIL_HEIGHT;}
  else if(i==expanded){
   int clip=SaveDC(dc);
   if(clip){IntersectClipRect(dc,20,top,875,top+foldHeight);paintBosses(dc,r,top);RestoreDC(dc,clip);}
   top+=foldHeight;
  }
 }
 RestoreDC(dc,saved);
}
