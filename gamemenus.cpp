#include <windows.h>
#include "myconsole.h"
#include "globalvariables.h"
#include "gamefunctions.h"
#include "scores.h"
#include "gamemenus.h"
#include "gamegraphics.h"
#include "gamecustomizations.h"

// Polls menu keys to update difficulty or speed units, redraws the current selections, and exits when Enter is pressed.
void setmenu()
{
    int key = 0, done = 0;
    while (done == 0)
    {
        drawsettingsmenu(diff, unit);
        key = CheckKeyPressed(30);
        if (key == '1') diff = 0;
        else if (key == '2') diff = 1;
        else if (key == '3') diff = 2;
        else if (key == '4') unit = 1 - unit;
        else if (key == '5')
        {
            int confirm = 0;
            while (confirm == 0)
            {
                drawclearhighscoresconfirm();
                confirm = CheckKeyPressed(50);
            }
            if (confirm == 'Y' || confirm == 'y')
            {
                clearhighdistances();
                resetenginetune();
            }
        }
        else if (key == VK_RETURN) done = 1;
        Sleep(300);
    }
}

// Displays pause choices and polls input until Enter resumes or Escape sets gameover.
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

// Saves the final distance once, redraws game-over results, and handles Enter or the distance-leaderboard key until return.
void overmenu()
{
    losingsound();
    int key = 0, done = 0;
    savedistance();
    while (done == 0)
    {
        drawgameover(dist);
        key = CheckKeyPressed(25);
        if (key == VK_RETURN)
            done = 1;
        else if (key == 'H' || key == 'h') 
            showhighdistances();
        Sleep(15);
    }
}
