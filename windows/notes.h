// Local, bilingual highlights. No release-feed request when browsing this screen.
static void paintNotes(H dc){
 char *headings[][3]={
  {T("Netteté","Clarity"),T("Navigation","Navigation"),T("Réglages","Settings")},
  {T("Interface","Interface"),T("Personnalisation","Personalization"),T("Statistiques","Statistics")},
  {T("Couleurs","Colors"),T("Mises à jour","Updates"),T("Export","Export")},
  {T("Chasse","Hunt"),T("Synchronisation","Sync"),T("Résultats","Results")}
 };
 char *details[][3]={
  {T("Le texte et les boutons restent nets quand tu agrandis la fenêtre.","Text and controls render at the size of your window."),
   T("Accès direct à l’accueil, aux statistiques et aux réglages. Le mode compact masque la barre latérale.","Jump to Home, Statistics or Settings. Compact mode hides the sidebar."),
   T("Les options générales ont chacune une description et un interrupteur à droite.","General options now have a short description and a switch on the right.")},
  {T("Fenêtre redimensionnable, mode compact et nouvel emblème.","Resizable window, compact mode and a new emblem."),
   T("Aperçu de 11 thèmes au survol. Le bilan PNG reprend le thème choisi.","Preview 11 themes on hover. Your PNG matches the selected theme."),
   T("Graphique de régularité, podium et copie du bilan pour Discord.","Consistency chart, podium and clipboard sharing for Discord.")},
  {T("Choisis tes couleurs sur la palette ou saisis un code HEX.","Pick a color from the spectrum or enter a hex code."),
   T("Clique sur la notification orange pour afficher la mise à jour. Redémarrage automatique après vérification.","Click the orange notice to open updates. Automatic restart after verification."),
   T("Les libellés de l’image suivent la langue de l’application.","Image labels follow the app language.")},
  {T("Une alerte signale les Eidolons abattus. Les captures restent silencieuses.","A kill indicator appears for defeated Eidolons. Captures remain silent."),
   T("Un indicateur discret affiche l’état de la connexion au relais.","A small dot shows relay connection status."),
   T("Une étoile indique la meilleure run. Le PNG inclut la date et les totaux.","A star marks the best run. The PNG includes the date and totals.")}
 };
 label(dc,26,24,big,WHITE,caption(NOTES));
 panelText(dc,26,64,T("Dernières versions incluses dans l’application","Recent versions included with this app"));
 rect(dc,196,104,1,418,EDGE);
 label(dc,222,107,big,WHITE,caption(FIRST_VERSION+releaseIndex));
 if(!releaseIndex){
  roundBox(dc,366,110,110,27,PANEL,EDGE);
  label(dc,389,114,tiny,OK,T("Installée","Installed"));
 }
 for(int i=0;i<3;i++){
  int y=164+i*118;
  roundBox(dc,220,y,474,106,SURFACE,EDGE);
  label(dc,240,y+15,font,OK,headings[releaseIndex][i]);
  int r[]={240,y+44,675,y+100};
  SelectObject(dc,font);SetTextColor(dc,WHITE);
  DrawTextA(dc,details[releaseIndex][i],-1,r,16|0x800);
 }
}
