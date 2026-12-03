#ifndef globalguard
#define globalguard

#include "constantvariables.h"

extern int carlane[maxcars], cary[maxcars], cartype[maxcars];
extern int carcolor[maxcars], caractive[maxcars];
extern int itemlane[maxitems], itemy[maxitems], itemtype[maxitems], itemactive[maxitems];

extern int diff, unit;

extern int bikelane, speed, fuel, nitro;
extern int dist, crashes;
extern int safetime, invtime;
extern int carclock, itemclock, fuelclock;
extern int roadoff, gameover;

#endif
