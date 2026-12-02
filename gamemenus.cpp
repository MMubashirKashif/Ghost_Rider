#include <windows.h>
#include "myconsole.h"
#include "globalvariables.h"
#include "gamefunctions.h"
#include "scores.h"
#include "gamemenus.h"
#include "gamegraphics.h"

// Displays settings and updates difficulty or speed units until Enter is pressed.
// It polls menu keys, updates global settings, redraws the current selections, and sleeps between checks.
void setmenu()
{
    int key = 0, done = 0;
    while (done == 0)
    {
        ClearScreen(); writeat(40, 4, "Game Settings");
        writeat(35, 8, "1) Easy   2) Medium   3) Hard");
        writeat(35, 10, "4 Toggle Km/h / Mile/h");
        writeat(35, 12, "------------------------------------");
        writeat(35, 18, "Press Enter When Done");
        key = CheckKeyPressed(30);
        if (key == '1') diff = 0;
        else if (key == '2') diff = 1;
        else if (key == '3') diff = 2;
        else if (key == '4') unit = 1 - unit;
        else if (key == VK_RETURN) done = 1;
        if (diff == 0) {
            writeat(35, 14, "Current Difficulty Level = Easy");
        }
        else if (diff == 1) {
            writeat(35, 14, "Current Difficulty Level = Medium");
        }
        else if (diff == 2) {
            writeat(35, 14, "Current Difficulty Level = Hard");
        }
        if (unit == 0) {
            writeat(35, 16, "Current Speed Unit = Km/h");
        }
        else if (unit == 1) {
            writeat(35, 16, "Current Speed Unit = Mile/h");
        }

        Sleep(300);
    }
}

// Pauses gameplay until Enter resumes or Escape marks the game as over.
// It displays pause choices and polls input until it resumes or sets gameover on Escape.
void pausemenu()
{
    int key = 0, done = 0;
    while (done == 0)
    {
        drawpausemenu();
        key = CheckKeyPressed(25);
        if (key == VK_RETURN) 
            done = 1;
        else if (key == ESCKEY) 
        {
            gameover = 1;
            done = 1;
        }
        Sleep(15);
    }
}

// Saves the final score and displays game-over options until the player returns.
// It saves once, redraws the result screen, and handles Enter or the high-score key in a loop.
void overmenu()
{
    losingsound();
    int key = 0, done = 0;
    savescore();
    while (done == 0)
    {
        drawgameover(score, dist);
        key = CheckKeyPressed(25);
        if (key == VK_RETURN)
            done = 1;
        else if (key == 'H' || key == 'h') 
            showscores();
        Sleep(15);
    }
}
