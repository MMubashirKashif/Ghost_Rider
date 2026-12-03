#include "gamecustomizations.h"
#include "gamecustomizations.h"
#include "gamegraphics.h"
#include "myconsole.h"
#include "scores.h"

static int enginelevel = 1;
static int bikecolorindex = 1;
static bool allenginetunesunlocked = false;

// Checks the global distance leaderboard and returns the highest tune unlocked by its recorded-distance thresholds.
int getmaxunlockedenginelevel()
{
    if (allenginetunesunlocked)
        return 4;

    int highestdistance = gethighestdistance();
    if (highestdistance >= 10000) return 4;
    if (highestdistance >= 6000) return 3;
    if (highestdistance >= 3000) return 2;
    return 1;
}

// Enables all engine tune levels for this session using an override without changing recorded distances.
void unlockallenginetunes()
{
    allenginetunesunlocked = true;
}

// Resets the selected tune to the always-available level one and disables the all-tunes cheat override.
void resetenginetune()
{
    enginelevel = 1;
    allenginetunesunlocked = false;
}

// Maps engine tune levels one through four to their speed caps, defaulting to level one's cap.
int getbikemaxspeed()
{
    if (enginelevel == 2) return 140;
    else if (enginelevel == 3) return 160;
    else if (enginelevel == 4) return 180;
    else return 120;
}

// Maps a bike appearance choice to its RGB value and defaults invalid indices to blue.
COLORREF getbikecolorforindex(int colorindex)
{
    if (colorindex == 0) return RGB(245, 245, 245);
    else if (colorindex == 1) return RGB(35, 105, 220);
    else if (colorindex == 2) return RGB(30, 170, 75);
    else if (colorindex == 3) return RGB(235, 70, 155);
    else if (colorindex == 4) return RGB(220, 25, 30);
    else if (colorindex == 5) return RGB(240, 120, 25);
    else return RGB(35, 105, 220);
}

// Returns the selected garage body color by passing the stored index through the color lookup.
COLORREF getbikecolor()
{
    return getbikecolorforindex(bikecolorindex);
}

// Redraws the engine or appearance page, applies numeric selections, and uses Escape to navigate or leave the garage.
void gamecustomizationsmenu()
{
    int page = bikegaragehome;
    int maxunlockedlevel = getmaxunlockedenginelevel();
    int key;

    if (enginelevel > maxunlockedlevel)
        enginelevel = 1;

    while (true)
    {
        drawbikegarage(page, enginelevel, bikecolorindex, maxunlockedlevel);
        key = CheckKeyPressed(50);

        if (page == bikegaragehome)
        {
            if (key == '1')
                page = bikeenginetunes;
            else if (key == '2')
                page = bikeappearance;
            else if (key == '3' || key == ESCKEY)
                return;
        }
        else if (page == bikeenginetunes)
        {
            if (key >= '1' && key <= '4')
            {
                int requestedlevel = key - '0';
                if (requestedlevel <= maxunlockedlevel)
                    enginelevel = requestedlevel;
            }
            else if (key == ESCKEY)
                page = bikegaragehome;
        }
        else
        {
            if (key >= '1' && key <= '6')
                bikecolorindex = key - '1';
            else if (key == ESCKEY)
                page = bikegaragehome;
        }
    }
}
