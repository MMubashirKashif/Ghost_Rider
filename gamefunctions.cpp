#include <windows.h>
#include "myconsole.h"
#include "constantvariables.h"
#include "globalvariables.h"
#include "gamegraphics.h"
#include "traffic.h"
#include "items.h"
#include "gamemenus.h"
#include "gamefunctions.h"
void winningsound() {
    Beep(523, 200);
    Beep(659, 200);
    Beep(784, 200);
    Beep(1047, 500);
}
void losingsound() {
    Beep(250 , 250);
    Beep(250, 250);
    Beep(250, 250);
    Beep(494, 400);
    Beep(466, 400);
    Beep(440, 400);
    Beep(100, 900);
}
void pickupsound() {
    Beep(988, 60);
    Beep(1320, 120);
}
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

void makeline(char line[], const char first[], int number, const char last[])
{
    int i = 0, j = 0;
    char numstr[12];
    while (first[i] != '\0') { line[i] = first[i]; i++; }
    numtext(numstr, number);
    while (numstr[j] != '\0') { line[i] = numstr[j]; i++; j++; }
    j = 0;
    while (last[j] != '\0') { line[i] = last[j]; i++; j++; }
    line[i] = '\0';
}

void writeat(int x, int y, const char text[])
{
    OutputString(x, y, (char*)text);
}

void waitkey()
{
    int key = 0;
    while (key == 0)
    {
        key = CheckKeyPressed(20);
        Sleep(10);
    }
}

void clearobjs()
{
    int i;
    for (i = 0; i < maxcars; i++) caractive[i] = 0;
    for (i = 0; i < maxitems; i++) itemactive[i] = 0;
}

void initgame()
{
    bikelane = 1; speed = 30; fuel = 100; nitro = 0;
    score = 0; dist = 0; crashes = 0;
    safetime = 90; invtime = 0;
    carclock = 0; itemclock = 0; fuelclock = 0;
    roadoff = 0; combo = 0; gameover = 0;
    clearobjs();
}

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
                    caractive[i] = 0; combo = 0; crashes++;
                    if (speed < 40 && crashes == 1)
                    {
                        speed = 20; invtime = 57;
                    }
                    else gameover = 1;
                }
            }
        }
    }
}

void updatefuel()
{
    int interval = 65 - speed / 5;
    if (interval < 25) interval = 25;
    fuelclock++;
    if (fuelclock >= interval) { fuel--; fuelclock = 0; }
    if (fuel <= 0) { fuel = 0; gameover = 1; }
}

void updategame(int key)
{
    int maxspeed = 180;
    if (diff == 0) maxspeed = 150;
    else if (diff == 2) maxspeed = 210;

    if (key == 'W' || key == 'w' || key == UPKEY)
    {
        speed = speed + 5;
        if (speed > maxspeed) speed = maxspeed;
    }
    else if (key == 'S' || key == 's' || key == DOWNKEY)
    {
        speed = speed - 8;
        if (speed < 0) speed = 0;
    }

    if ((key == 'A' || key == 'a' || key == LEFTKEY) && bikelane > 0) bikelane--;
    else if ((key == 'D' || key == 'd' || key == RIGHTKEY) && bikelane < 2) bikelane++;
    if ((key == 'N' || key == 'n') && nitro > 0)
    {
        Beep(2400, 15);
        Beep(2900, 15);
        for (int i = 500; i <= 1700; i = i + 150) {
            Beep(i, 10);
        }
        Beep(2200, 50);
        speed = speed + 25;
        if (speed > 220) speed = 220;
        nitro = nitro - 15;
        if (nitro < 0) nitro = 0;
    }

    updatefuel();
    if (safetime > 0) safetime--;
    if (invtime > 0) invtime--;
    roadoff = (roadoff + 2 + speed / 10) % 95;
    dist = dist + speed / 25;
    if (speed >= 100) score++;
    spawncar(); movecars(); spawnitem(); moveitems(); checkcrash();
}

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

        Sleep(35);
    }

    showcursor(true);
    overmenu();
}
