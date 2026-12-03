#include <cstdlib>
#include "constantvariables.h"
#include "globalvariables.h"
#include "items.h"
#include"gamefunctions.h"

// Waits for the spawn counter, finds a free slot and lane clear of nearby traffic, then assigns a cycled pickup type and position.
void spawnitem()
{
    int i = 0, j, lane, candidate, carheight, blocked;
    int position;
    const int itemspawny = 110;
    const int safetygap = 45;
    static int dropcycle = 0;

    if (itemclock < 100)
        itemclock++;

    if (itemclock < 100)
        return;

    while (i < maxitems && itemactive[i] == 1)
        i++;

    if (i == maxitems)
        return;

    lane = -1;
    candidate = rand() % 3;

    for (int offset = 0; offset < 3; offset++)
    {
        int testlane = (candidate + offset) % 3;
        blocked = 0;

        for (j = 0; j < maxcars; j++)
        {
            if (caractive[j] == 1 && carlane[j] == testlane)
            {
                if (cartype[j] == 1)
                    carheight = 85;
                else
                    carheight = 65;

                if (cary[j] < itemspawny + 27 + safetygap &&
                    cary[j] + carheight > itemspawny - safetygap)
                {
                    blocked = 1;
                    break;
                }
            }
        }

        if (!blocked)
        {
            lane = testlane;
            break;
        }
    }

    if (lane == -1)
        return;

    itemclock = 0;
    itemlane[i] = lane;
    itemy[i] = itemspawny;

    position = dropcycle % 10;
    if (position == 2 || position == 5 || position == 8)
        itemtype[i] = 1;
    else
        itemtype[i] = 0;

    dropcycle++;
    itemactive[i] = 1;
}

// Moves active pickups at speed/15, removes missed ones, and awards clamped fuel or nitro when collected.
void moveitems()
{
    int i;
    for (i = 0; i < maxitems; i++)
    {
        if (itemactive[i] == 1)
        {
            itemy[i] = itemy[i] + speed / 15;
            if (itemy[i] > screenh)
                itemactive[i] = 0;
            else if (itemlane[i] == bikelane && itemy[i] + 27 >= playery - 30 && itemy[i] <= playery + 45)
            {
                if (itemtype[i] == 0)
                {
                    fuel = fuel + 15;
                    if (fuel > 100)
                        fuel = 100;
                    pickupsound();
                }
                else
                {
                    nitro = nitro + 10;
                    if (nitro > 100)
                        nitro = 100;
                    pickupsound();
                }
                itemactive[i] = 0;
            }
        }
    }
}
