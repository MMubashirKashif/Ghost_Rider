#include "cheats.h"
#include "gamecustomizations.h"
#include "gamegraphics.h"
#include "myconsole.h"

// Handles the evaluator prompt, keeps NO on-screen, and returns only after YES is selected.
static void evaluatorprompt()
{
    bool rejected = false;
    while (true)
    {
        drawevaluatorprompt(rejected);
        int key = CheckKeyPressed(50);
        if (key == '1')
        {
            drawevaluatorthankyou();
            Sleep(2000);
            return;
        }
        if (key == '2')
            rejected = true;
    }
}

// Displays cheat options and handles tune unlocking, evaluator entry, and return to the lobby.
static void cheatsmenu()
{
    bool tunesunlocked = false;
    while (true)
    {
        drawcheatsmenu(tunesunlocked);
        int key = CheckKeyPressed(50);
        if (key == '1')
        {
            unlockallenginetunes();
            tunesunlocked = true;
        }
        else if (key == 'E' || key == 'e')
        {
            evaluatorprompt();
            return;
        }
        else if (key == ESCKEY)
            return;
    }
}

// Detects the typed lobby keyword, opens the cheat menu, and leaves other lobby input untouched.
bool processlobbycheatkey(int key)
{
    static int sequenceposition = 0;
    const int sequence[] = { 'E', 'V', 'A', 'L' };

    if (key == 0)
        return false;

    if (key >= 'a' && key <= 'z')
        key -= 'a' - 'A';

    if (key == sequence[sequenceposition])
    {
        sequenceposition++;
        if (sequenceposition == 4)
        {
            sequenceposition = 0;
            cheatsmenu();
            return true;
        }
    }
    else
    {
        if (key == sequence[0])
            sequenceposition = 1;
        else
            sequenceposition = 0;
    }

    return false;
}
