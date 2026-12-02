#include <cstdlib>
#include "constantvariables.h"
#include "globalvariables.h"
#include "items.h"
#include"gamefunctions.h"

// Periodically creates a pickup in a lane clear of nearby traffic and cycles its type.
// It waits for the spawn counter, finds a free slot and safe lane, then assigns type and position.
void spawnitem()
{
    int i = 0, j, lane, candidate, carHeight, blocked;
    int position;
    const int itemSpawnY = 110;
    const int safetyGap = 45;
    static int dropCycle = 0;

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
        int testLane = (candidate + offset) % 3;
        blocked = 0;

        for (j = 0; j < maxcars; j++)
        {
            if (caractive[j] == 1 && carlane[j] == testLane)
            {
                if (cartype[j] == 1)
                    carHeight = 85;
                else
                    carHeight = 65;

                if (cary[j] < itemSpawnY + 27 + safetyGap &&
                    cary[j] + carHeight > itemSpawnY - safetyGap)
                {
                    blocked = 1;
                    break;
                }
            }
        }

        if (!blocked)
        {
            lane = testLane;
            break;
        }
    }

    if (lane == -1)
        return;

    itemclock = 0;
    itemlane[i] = lane;
    itemy[i] = itemSpawnY;

    position = dropCycle % 10;
    if (position == 2 || position == 5 || position == 8)
        itemtype[i] = 1;
    else
        itemtype[i] = 0;

    dropCycle++;
    itemactive[i] = 1;
}

// Advances active pickups, removes missed ones, and awards fuel, nitro, and score on collection.
// It moves each active item at speed/15 to match traffic, then collects or removes it and clamps rewards.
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
                score = score + 25; 
                itemactive[i] = 0;
            }
        }
    }
}
