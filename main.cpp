#include <cstdlib>
#include <windows.h>
#include "myconsole.h"
#include "gamefunctions.h"
#include "scores.h"
#include "gamemenus.h"

int main()
{
    int choice;
    srand(1);
    SetWindowTitle((char*)"2D Ghost Rider");
    SetWindowSize(120, 40);
    while (true)
    {
        ClearScreen();
        writeat(35, 5, "==========================================");
        writeat(42, 7, "2D Ghost Rider");
        writeat(35, 9, "==========================================");
        writeat(43, 13, "1 Play Game");
        writeat(43, 15, "2 Settings");
        writeat(43, 17, "3 Instructions");
        writeat(43, 19, "4 High Scores");
        writeat(43, 21, "5 Exit");
        choice = CheckKeyPressed(30);
        if (choice == '1') playgame();
        else if (choice == '2') setmenu();
        else if (choice == '3') helpmenu();
        else if (choice == '4') showscores();
        else if (choice == '5') break;
        Sleep(20);
    }
    return 0;
}
