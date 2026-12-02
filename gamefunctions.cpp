#include <windows.h>
#include <atomic>
#include <thread>
#include "myconsole.h"
#include "constantvariables.h"
#include "globalvariables.h"
#include "gamegraphics.h"
#include "traffic.h"
#include "items.h"
#include "gamemenus.h"
#include "gamefunctions.h"

DWORD nitroStartTime = 0;
bool nitroActive = false;
std::atomic<bool> lobbySoundActive(false);
std::thread lobbySoundThread;

// Starts the repeating lobby music on a worker thread so menus remain responsive.
// It plays a short 16-note Beep melody in a loop until stoplobbysound clears its run flag.
void lobbysound()
{
    if (lobbySoundActive.load())
        return;

    if (lobbySoundThread.joinable())
        lobbySoundThread.join();

    lobbySoundActive = true;
    lobbySoundThread = std::thread([]()
    {
        const int melody[][2] = {
            { 523, 220 }, { 659, 220 }, { 784, 220 }, { 659, 220 },
            { 587, 220 }, { 698, 220 }, { 880, 220 }, { 698, 220 },
            { 523, 220 }, { 659, 220 }, { 784, 220 }, { 988, 220 },
            { 880, 220 }, { 784, 220 }, { 659, 220 }, { 523, 220 }
        };

        while (lobbySoundActive.load())
        {
            for (int i = 0; i < 16 && lobbySoundActive.load(); i++)
            {
                Beep(melody[i][0], melody[i][1]);
                Sleep(40);
            }
        }
    });
}

// Stops lobby music and waits for its worker thread to finish.
// Clearing the run flag lets playback stop after its current short note, then join safely.
void stoplobbysound()
{
    lobbySoundActive = false;
    if (lobbySoundThread.joinable())
        lobbySoundThread.join();
}

// Plays a short warning tone when the player has insufficient nitro.
// It calls Beep once with a low frequency and short duration.
void lessnitrosound()
{
    Beep(350, 120);
}

// Plays the ascending tone sequence used when nitro is activated.
// It calls Beep three times with increasing frequencies to form the cue.
void nitrosound() {
    Beep(2000, 50);
    
    Beep(2200, 50);

    Beep(2400, 100);
}

// Plays the descending game-over sound sequence.
// It calls Beep repeatedly with changing frequencies and durations.
void losingsound() {
    
    Beep(250, 250);
    Beep(500, 400);
    Beep(450, 400);
    Beep(400, 400);
    Beep(300, 800);
}

// Plays the pickup sound when the player collects an item.
// It calls Beep twice, increasing the tone frequency for the second note.
void pickupsound() {
    Beep(1000, 60);
    Beep(1300, 120);
}

// Converts an integer to a null-terminated decimal string, including a sign when needed.
// It extracts digits in reverse order, then copies them backward into the output buffer.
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

// Joins a prefix, integer value, and suffix into the caller-provided line buffer.
// It copies each component in sequence, converting the number first with numtext.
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

// Writes text at the requested console coordinates through the console helper.
// It forwards the coordinates and text to OutputString.
void writeat(int x, int y, const char text[])
{
    OutputString(x, y, (char*)text);
}

// Waits until a key is detected, polling the console input helper.
// It repeats timed key checks with short sleeps until a nonzero key value arrives.
void waitkey()
{
    int key = 0;
    while (key == 0)
    {
        key = CheckKeyPressed(20);
        Sleep(10);
    }
}

// Marks every traffic car and collectible as inactive for a fresh game.
// It loops over both fixed-size object arrays and clears each active flag.
void clearobjs()
{
    int i;
    for (i = 0; i < maxcars; i++) 
        caractive[i] = 0;
    for (i = 0; i < maxitems; i++) 
        itemactive[i] = 0;
}

// Resets game state and clears active objects before a new play session.
// It restores gameplay globals and nitro state to defaults, then calls clearobjs.
void initgame()
{
    bikelane = 1; speed = 30; fuel = 100; nitro = 0;
    score = 0; dist = 0; crashes = 0;
    safetime = 90; invtime = 0;
    carclock = 0; itemclock = 0; fuelclock = 0;
    roadoff = 0; combo = 0; gameover = 0;
    nitroStartTime = 0;
    nitroActive = false;
    clearobjs();
}

// Checks lane overlap with active cars and applies crash, invulnerability, or game-over state.
// It scans active cars in the bike's lane and tests vertical overlap when protection expires.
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
                        speed = 20; invtime = 60;
                    }
                    else gameover = 1;
                }
            }
        }
    }
}

// Drains fuel over time and ends the game when the tank is empty.
// It decrements fuel on each tenth tick, clamps it at zero, and sets gameover when empty.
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

// Applies player input, timers, movement progression, spawning, and collision updates for one tick.
// It handles nitro and controls first, updates counters and distance, then advances objects and collisions.
void updategame(int key)
{
    int maxspeed = 180;
    bool nitroEnded = false;

    if (nitroActive && (DWORD)(GetTickCount() - nitroStartTime) >= 3000)
    {
        nitroActive = false;
        speed = 180;
        nitroEnded = true;
    }

    if (nitroActive)
    {
        if (key == 'S' || key == 's' || key == DOWNKEY)
        {
            nitroActive = false;
            speed = 180;
            nitroEnded = true;
        }
    }
    else if (!nitroEnded)
    {
        if (key == 'W' || key == 'w' || key == UPKEY)
        {
            speed = speed + 5;
            if (speed > maxspeed) speed = maxspeed;
        }
        else if (key == 'S' || key == 's' || key == DOWNKEY)
        {
            speed = speed - 10;
            if (speed < 0) speed = 0;
        }
    }

    if ((key == 'A' || key == 'a' || key == LEFTKEY) && bikelane > 0)
        bikelane--;
    else if ((key == 'D' || key == 'd' || key == RIGHTKEY) && bikelane < 2)
        bikelane++;

    if ((key == 'N' || key == 'n'))
    {
        if (nitro >= 20)
        {
            nitrosound();
            speed = 220;
            nitroStartTime = GetTickCount();
            nitroActive = true;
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
    dist = dist + speed / 25;
    if (speed >= 100)
        score++;

    spawncar(); movecars(); spawnitem(); moveitems(); checkcrash();
}

// Initializes and runs the gameplay loop, rendering each tick until the session ends.
// It polls input, handles pause, updates and draws while active, then restores the cursor and opens game over.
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
