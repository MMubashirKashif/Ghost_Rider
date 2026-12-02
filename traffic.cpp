#include <cstdlib>
#include <windows.h>
#include "constantvariables.h"
#include "globalvariables.h"
#include "traffic.h"

// Spawns a car at the difficulty-dependent interval when a lane has enough clearance.
// It counts ticks, finds an inactive slot, checks a random lane for spacing, then initializes the car.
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
                carpassed[i] = 0;
                caractive[i] = 1;
            }
        }
    }
}

// Advances active cars, awards points for passing them, and deactivates off-screen cars.
// It moves active cars at speed/15 pixels per tick, scores each pass once, and removes cars beyond the screen.
void movecars()
{
    int i, movement = speed / 15;
    for (i = 0; i < maxcars; i++)
    {
        if (caractive[i] == 1)
        {
            cary[i] = cary[i] + movement;
            if (carpassed[i] == 0 && cary[i] > playery + 55)
            {
                carpassed[i] = 1; 
                combo++; 
                score = score + 10;
                if (combo >= 3)
                    score = score + combo * 2;
            }
            if (cary[i] > screenh)
             caractive[i] = 0;
        }
    }
}
