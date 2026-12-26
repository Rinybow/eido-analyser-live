static void groupCard(H dc,int x,char*title,RunGroup *group){
 char text[96];
 roundBox(dc,x,92,324,110,SURFACE,EDGE);
 sprintf(text,"%s   ·   %d",title,group->count);
 label(dc,x+16,104,medium,WHITE,text);
 panelText(dc,x+16,139,T("Meilleur","Best"));
 panelText(dc,x+174,139,T("Moyenne","Average"));
 label(dc,x+16,160,mono,GOLD,fmt(group->timed?group->best:NONE));
 label(dc,x+174,160,mono,WHITE,fmt(group->timed?group->average:NONE));
}
static void paintArchive(H dc){
 char lineText[128];
 label(dc,30,31,medium,WHITE,T("Historique local","Local history"));
 if(loading){panelText(dc,32,115,T("Lecture des sauvegardes...","Reading saved runs..."));return;}
 if(!saved.count){
  panelText(dc,32,115,saved.error?T("Dossier inaccessible","Folder unavailable"):
    T("Aucune run lisible dans ce dossier.","No readable runs in this folder."));
  return;
 }
 groupCard(dc,26,T("Trios","Tricaps"),&saved.trio);
 groupCard(dc,370,T("Teralysts seuls","Teralyst only"),&saved.tera);
 SavedRun *r=&saved.runs[selected];
 sprintf(lineText,T("Run %d / %d    ·    %s UTC","Run %d / %d    ·    %s UTC"),selected+1,saved.count,r->date);
 label(dc,32,218,font,WHITE,lineText);
 sprintf(lineText,"%s  %s    ·    %s  %s",T("Temps","Time"),fmt(savedTime(r)), "Extraction",fmt(r->time[0][EXIT_MS]));
 label(dc,32,245,font,OK,lineText);
 roundBox(dc,26,280,670,225,SURFACE,EDGE);
 char*columns[]={"Eidolon","Water","Capshot","Last Limb",T("Autel","Shrine")};
 int x[]={42,208,322,435,575};
 for(int i=0;i<5;i++)panelText(dc,x[i],294,columns[i]);
 for(int i=0;i<r->count;i++){
  int y=321+i*60;
  label(dc,42,y,font,WHITE,name(i));
  panelText(dc,42,y+23,r->result[i]?result(r->result[i]):T("Inachevé","Unfinished"));
  int fields[]={0,6,LAST_MS,SHRINE_MS};
  for(int j=0;j<4;j++)label(dc,x[j+1],y,mono,WHITE,fmt(r->time[i][fields[j]]));
  char *p=lineText;
  for(int j=1;j<(i?6:4);j++)p+=sprintf(p,"%s   ",fmt(r->time[i][j]));
  panelText(dc,208,y+23,lineText);
 }
 sprintf(lineText,T("Fichiers ignorés · %d   %s","Skipped files · %d   %s"),saved.skipped,
  saved.error?T("Lecture partielle","Partial scan"):saved.limited?T("200 plus récents","Newest 200"):"");
 panelText(dc,32,535,lineText);
}
