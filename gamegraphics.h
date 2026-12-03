#ifndef gfxguard
#define gfxguard

#include <windows.h>

void drawcar(int x, int y, int body);
void drawbike(int x, int y);
void drawbike(int x, int y, COLORREF bodycolor);
void drawroad();
void drawcars();
void drawitems();
void drawhud();
void drawgame();
void drawlobby();
void drawcredits();
void drawbikeshop();
void drawbikegarage(int page, int selectedlevel, int selectedcolor, int maxunlockedlevel);
void drawsettingsmenu(int difficulty, int unit);
void drawclearhighscoresconfirm();
void drawcheatsmenu(bool tunesunlocked);
void drawevaluatorprompt(bool rejected);
void drawevaluatorthankyou();
void drawgameover(int finaldistance);
void drawhighdistances(const int distances[3][5]);
void drawpausemenu();
void showcursor(bool show);

#endif