#include <windows.h>
#include <windows.h>
#include "myconsole.h"
#include "constantvariables.h"
#include "globalvariables.h"
#include "gamegraphics.h"
#include "gamecustomizations.h"
#include "traffic.h"
#include "items.h"
#include "gamemenus.h"
#include "gamefunctions.h"

unsigned long nitrostarttime = 0;
bool nitroactive = false;

// Plays one short, low-frequency warning tone when the player has insufficient nitro.
void lessnitrosound()
{
    Beep(350, 120);
}

// Plays an ascending three-note Beep sequence when nitro is activated.
void nitrosound() {
    Beep(2000, 50);
    
    Beep(2200, 50);

    Beep(2400, 100);
}

// Plays the descending game-over sound using repeated Beep calls with changing frequencies and durations.
void losingsound() {
    
    Beep(250, 250);
    Beep(500, 400);
    Beep(450, 400);
    Beep(400, 400);
    Beep(300, 800);
}

// Plays two rising Beep tones when the player collects an item.
void pickupsound() {
    Beep(1000, 60);
    Beep(1300, 120);
}

// Converts an integer, including its sign, to a null-terminated string by reversing extracted decimal digits.
void numtext(char text[], int value)
{
    char digits[12];
    int count = 0, i = 0;
    if (value == 0)
    {
        text[0] = '0';
        text[1] = '\0';
    }
    else
    {
        if (value < 0)
        {
            text[i] = '-';
            i++;
            value = -value;
        }
        while (value > 0)
        {
            digits[count] = (char)('0' + value % 10);
            count++;
            value = value / 10;
        }
        while (count > 0)
        {
            text[i] = digits[count - 1];
            i++;
            count--;
        }
        text[i] = '\0';
    }
}

// Joins a prefix, a numtext-converted integer, and a suffix sequentially in the caller-provided line buffer.
void makeline(char line[], const char first[], int number, const char last[])
{
    int i = 0, j = 0;
    char numstr[12];
    while (first[i] != '\0') 
    { 
        line[i] = first[i];
        i++;
    }
    numtext(numstr, number);
    while (numstr[j] != '\0') 
    {
        line[i] = numstr[j]; 
        i++;
        j++; 
    }
    j = 0;
    while (last[j] != '\0')
    { 
        line[i] = last[j]; 
        i++;
        j++;
    }
    line[i] = '\0';
}

// Writes text at the requested console coordinates by forwarding the values to OutputString.
void writeat(int x, int y, const char text[])
{
    OutputString(x, y, (char*)text);
}

// Polls the console input helper with short sleeps until a nonzero key value arrives.
void waitkey()
{
    int key = 0;
    while (key == 0)
    {
        key = CheckKeyPressed(20);
        Sleep(10);
    }
}

// Loops over the fixed-size traffic and collectible arrays and clears each active flag for a fresh game.
void clearobjs()
{
    int i;
    for (i = 0; i < maxcars; i++) 
        caractive[i] = 0;
    for (i = 0; i < maxitems; i++) 
        itemactive[i] = 0;
}

// Restores gameplay and nitro globals to their defaults, then calls clearobjs before a new session.
void initgame()
{
    bikelane = 1; speed = 30; fuel = 100; nitro = 0;
    dist = 0; crashes = 0;
    safetime = 117; invtime = 0;
    carclock = 0; itemclock = 0; fuelclock = 0;
    roadoff = 0; gameover = 0;
    nitrostarttime = 0;
    nitroactive = false;
    clearobjs();
}

// Scans active cars in the bike's lane for vertical overlap and applies crash, invulnerability, or game-over state.
void checkcrash()
{
    int i;
    if (safetime == 0 && invtime == 0)
    {
        for (i = 0; i < maxcars; i++)
        {
            if (caractive[i] == 1 && carlane[i] == bikelane)
            {
                if (cary[i] + 65 >= playery - 30 && cary[i] <= playery + 45)
                {
                    caractive[i] = 0; crashes++;
                    if (speed < 40 && crashes == 1)
                    {
                        speed = 20; invtime = 60;
                    }
                    else gameover = 1;
                }
            }
        }
    }
}

// Decrements fuel every tenth tick, clamps it at zero, and sets gameover when the tank empties.
 void updatefuel()
{

    fuelclock++;

    if (fuelclock >= 10)
    {
        fuel--;
        fuelclock = 0;
    }

    if (fuel <= 0)
    {
        fuel = 0;
        gameover = 1;
    }
}

// Applies controls and engine limits, boosts current speed by 40 for five seconds with nitro, restores the tune cap, then updates game state.
void updategame(int key)
{
    int maxspeed = getbikemaxspeed();

    if (nitroactive && GetTickCount() - nitrostarttime >= 5000)
    {
        nitroactive = false;
        if (speed > maxspeed)
            speed = maxspeed;
    }

    int currentmaxspeed = maxspeed;
    if (nitroactive)
        currentmaxspeed += 40;
    if (key == 'W' || key == 'w' || key == UPKEY)
    {
        speed = speed + 5;
        if (speed > currentmaxspeed) speed = currentmaxspeed;
    }
    else if (key == 'S' || key == 's' || key == DOWNKEY)
    {
        speed = speed - 10;
        if (speed < 0) speed = 0;
    }

    if ((key == 'A' || key == 'a' || key == LEFTKEY) && bikelane > 0)
        bikelane--;
    else if ((key == 'D' || key == 'd' || key == RIGHTKEY) && bikelane < 2)
        bikelane++;

    if ((key == 'N' || key == 'n') && !nitroactive)
    {
        if (nitro >= 20)
        {
            nitrosound();
            nitrostarttime = GetTickCount();
            nitroactive = true;
            speed = speed + 40;
            if (speed > maxspeed + 40)
                speed = maxspeed + 40;
            nitro = nitro - 20;
        }
        else
        {
            lessnitrosound();
        }
    }

    updatefuel();
    if (safetime > 0)
        safetime--;
    if (invtime > 0) 
        invtime--;
    roadoff = roadoff+(speed/8);
    dist = dist + speed / 32;
    spawncar(); movecars(); spawnitem(); moveitems(); checkcrash();
}

// Polls input, handles pause, updates and renders each active tick, then restores the cursor and opens game over.
void playgame()
{
    int key;
    initgame();

    ClearScreen();
    showcursor(false);

    while (gameover == 0)
    {
        key = CheckKeyPressed(0);

        if (key == ESCKEY)
            pausemenu();
        else
            updategame(key);

        if (gameover == 0)
            drawgame();

        Sleep(30);
    }

    showcursor(true);
    overmenu();
}
