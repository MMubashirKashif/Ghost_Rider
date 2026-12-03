#ifndef gamecustomizationsguard
#define gamecustomizationsguard

#include <windows.h>

const int bikegaragehome = 0;
const int bikeenginetunes = 1;
const int bikeappearance = 2;

void gamecustomizationsmenu();
int getbikemaxspeed();
int getmaxunlockedenginelevel();
void resetenginetune();
void unlockallenginetunes();
COLORREF getbikecolor();
COLORREF getbikecolorforindex(int colorindex);

#endif
