#include <cstdlib>
#include "constantvariables.h"
#include "globalvariables.h"
#include "items.h"
#include"gamefunctions.h"

void spawnitem()
{
    int i = 0;
    itemclock++;
    if (itemclock >= 100)
    {
        itemclock = 0;
        while (i < maxitems && itemactive[i] == 1) 
            i++;
        if (i < maxitems)
        {
            itemlane[i] = rand() % 3; 
            itemy[i] = 110;
            itemtype[i] = rand() % 2;
            itemactive[i] = 1;
        }
    }
}

void moveitems()
{
    int i;
    for (i = 0; i < maxitems; i++)
    {
        if (itemactive[i] == 1)
        {
            itemy[i] = itemy[i] + speed /30;
            if (itemy[i] > screenh)
                itemactive[i] = 0;
            else if (itemlane[i] == bikelane && itemy[i] + 27 >= playery - 30 && itemy[i] <= playery + 45)
            {
                if (itemtype[i] == 0)
                {
                    fuel = fuel + 20;
                    if (fuel > 100) 
                        fuel = 100;
                    pickupsound();
                }
                else
                {
                    nitro = nitro + 25;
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
