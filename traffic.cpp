#include <cstdlib>
#include <windows.h>
#include "constantvariables.h"
#include "globalvariables.h"
#include "traffic.h"

// Counts the difficulty-dependent spawn interval, finds an inactive slot, checks a random lane's spacing, and initializes a car if clear.
void spawncar()
{
    int interval = 40, i = 0, lane, blocked, j;
    int colors[4];
    if (diff == 0) 
        interval = 50;
    else if (diff == 2) 
        interval = 30;
    carclock++;
    if (carclock >= interval)
    {
        carclock = 0;
        colors[0] = RGB(35, 90, 210); 
        colors[1] = RGB(190, 35, 35);
        colors[2] = RGB(210, 180, 25);
        colors[3] = RGB(160, 160, 175);
        while (i < maxcars && caractive[i] == 1)
            i++;
        if (i < maxcars)
        {
            lane = rand() % 3;
            blocked = 0;
            for (j = 0; j < maxcars; j++)
            {  
                if (caractive[j] == 1 && carlane[j] == lane && cary[j] < 110 + 85 + 90)
                    blocked = 1;
            }
            if (blocked == 0)
            {
                carlane[i] = lane; cary[i] = 110; cartype[i] = 0;
                if (rand() % 5 == 0) 
                    cartype[i] = 1;
                carcolor[i] = colors[rand() % 4];
                caractive[i] = 1;
            }
        }
    }
}

// Moves every active car by speed/15 pixels per tick and clears its active flag once it leaves the screen.
void movecars()
{
    int i, movement = speed / 15;
    for (i = 0; i < maxcars; i++)
    {
        if (caractive[i] == 1)
        {
            cary[i] = cary[i] + movement;
            if (cary[i] > screenh)
             caractive[i] = 0;
        }
    }
}
