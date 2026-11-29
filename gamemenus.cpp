#include <windows.h>
#include "myconsole.h"
#include "globalvariables.h"
#include "gamefunctions.h"
#include "scores.h"
#include "gamemenus.h"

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

void helpmenu()
{
    ClearScreen(); writeat(40, 4, "How to play");
    writeat(25, 8, "A / Left Arrow  = Move Left");
    writeat(25, 10, "D / Right Arrow = Move Right");
    writeat(25, 12, "W / Up Arrow = Accelerate");
    writeat(25, 14, "S / Down Arrow = Brake");
    writeat(25, 16, "N = Use Nitrous");
    writeat(25, 20, "ESC = Pause");
    writeat(30, 25, "Press any key to return"); waitkey();
}

void pausemenu()
{
    int key = 0, done = 0;
    ClearScreen(); 
    writeat(45, 10, "Game Paused");
    writeat(37, 14, "ENTER - Resume"); 
    writeat(37, 16, "ESC - End Game");
    while (done == 0)
    {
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

void overmenu()
{
    losingsound();
    char line[80];
    int key = 0, done = 0;
    savescore();
    while (done == 0)
    {
        ClearScreen(); writeat(42, 8, "Game Over");
        makeline(line, "Final Score = ", score, ""); 
        writeat(38, 12, line);
        makeline(line, "Distance = ", dist, " METRES"); 
        writeat(38, 14, line);
        writeat(35, 19, "ENTER - Main Menu"); 
        writeat(35, 21, "H - High Scores");
        key = CheckKeyPressed(25);
        if (key == VK_RETURN)
            done = 1;
        else if (key == 'H' || key == 'h') 
            showscores();
        Sleep(15);
    }
}
