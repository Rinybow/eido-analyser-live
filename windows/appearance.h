// Stable preference indices. Colors use Windows COLORREF byte order.
static const D colors[][7]={
 // base, card, button, border, accent, secondary text, timing
 {0x190e09,0x2b1b11,0x412b1b,0x58412a,0xdee674,0xc4ae97,0xffacbc},
 {0x121407,0x22250e,0x343c16,0x4a552b,0xb7f16b,0xb5be9b,0xa9d9ed},
 {0x200f14,0x331b23,0x492838,0x674056,0xffb2e3,0xccabbb,0xbba7ff},
 {0x090909,0x111315,0x182027,0x354357,0x8bd5f6,0xaebfc7,0xbce7ff},
 {0x0f1216,0x1d2028,0x253140,0x324962,0x7ec1ff,0xaab9cb,0x9fe0ff},
 {0x180b05,0x301c0e,0x472d18,0x6a462d,0xffdba6,0xd5bca4,0xfff0d7},
 {0x1b0911,0x301426,0x502841,0x714962,0xffaff0,0xdcbada,0xffd6c6},
 {0x17101d,0x27192e,0x3e2949,0x5e426b,0xd1afff,0xcdaccd,0xd0d8ff},
 {0x20150c,0x34261a,0x4c3922,0x72583d,0xffe379,0xe3c9ae,0xfff4d8},
 {0x0b0815,0x151027,0x20183c,0x38295e,0x8080ff,0xb9a7db,0xb6b8ff},
 {0x000000,0x090909,0x171717,0x393939,0xffffff,0xbdbdbd,0xe8e8e8}
};
enum { THEME_COUNT=sizeof colors/sizeof colors[0] };
static char*themeName(int id){
 char*names[]={ "Cetus",T("Aurore","Aurora"),T("Crépuscule","Dusk"),"Orokin","Amber",
 "Midnight","Amethyst","Sakura","Arctic","Crimson","OLED"};
 _Static_assert(sizeof names/sizeof names[0]==THEME_COUNT,"theme labels");
 return id==4?T("Ambre","Amber"):names[id];
}
static int themeOpen,themeHover,transition;
static int displayedTheme(void){
 return themeOpen&&themeHover>=0&&themeHover<THEME_COUNT?themeHover:theme;
}
#define BASE colors[displayedTheme()][0]
#define SURFACE colors[displayedTheme()][1]
#define PANEL colors[displayedTheme()][2]
#define EDGE colors[displayedTheme()][3]
#define OK colors[displayedTheme()][4]
#define DIM colors[displayedTheme()][5]
#define TIMING colors[displayedTheme()][6]

static H iconFont;
