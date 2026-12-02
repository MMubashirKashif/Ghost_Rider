#include <cstdlib>
#include <windows.h>
#include "myconsole.h"
#include "gamefunctions.h"
#include "scores.h"
#include "gamemenus.h"
#include "gamegraphics.h"

// Maximizes the console window while preserving its normal title bar and borders.
// It asks Windows to use the available work area without changing the window's styles.
void maximizegamewindow()
{
    HWND window = GetConsoleWindow();
    ShowWindow(window, SW_MAXIMIZE);
}

// Runs the lobby menu and dispatches gameplay, bike shop, scores, settings, credits, and exit.
// It redraws the road-themed lobby, starts music outside gameplay, and routes number keys to screens.
int main()
{
    int choice;

    SetWindowSize(120, 40);
    maximizegamewindow();
    showcursor(false);
    while (true)
    {
        lobbysound();
        drawlobby();
        choice = CheckKeyPressed(100);

        if (choice == '1')
        {
            stoplobbysound();
            playgame();
        }
        else if (choice == '2')
        {
            drawbikeshop();
            waitkey();
        }
        else if (choice == '3') showscores();
        else if (choice == '4') setmenu();
        else if (choice == '5')
        {
            drawcredits();
            waitkey();
        }
        else if (choice == '6') break;
    }

    stoplobbysound();
    showcursor(true);
    return 0;
}