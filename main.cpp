#include <cstdlib>
#include <windows.h>
#include "myconsole.h"
#include "gamefunctions.h"
#include "scores.h"
#include "gamemenus.h"
#include "gamegraphics.h"
#include "gamecustomizations.h"
#include "cheats.h"

// Maximizes the console window with its normal title bar and borders by asking Windows to use the available work area.
void maximizegamewindow()
{
    HWND window = GetConsoleWindow();
    ShowWindow(window, SW_MAXIMIZE);
}

// Runs the lobby menu, redraws its theme, starts music outside gameplay, and dispatches number-key choices to game screens.
int main()
{
    int choice;

    SetWindowSize(120, 40);
    maximizegamewindow();
    showcursor(false);
    while (true)
    {
        drawlobby();
        choice = CheckKeyPressed(100);

        if (processlobbycheatkey(choice))
            continue;

        if (choice == '1')playgame();
        else if (choice == '2')gamecustomizationsmenu();
        else if (choice == '3') showhighdistances();
        else if (choice == '4') setmenu();
        else if (choice == '5')
        {
            drawcredits();
            waitkey();
        }
        else if (choice == '6') break;
    }

    showcursor(true);
    return 0;
}