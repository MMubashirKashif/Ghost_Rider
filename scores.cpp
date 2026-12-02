#include <fstream>
#include "myconsole.h"
#include "globalvariables.h"
#include "gamefunctions.h"
#include "scores.h"

using namespace std;

// Loads score records and keeps the five highest values for each valid difficulty level.
// It zeroes the table, reads level/value pairs, validates levels, and inserts each value in rank order.
void loadscores(int scores[3][5])
{
    int i, j, level, value;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 5; j++)
            scores[i][j] = 0;
    ifstream input("highscores.txt");
    while (input >> level >> value)
    {
        if (level >= 0 && level <= 2)
        {
            for (i = 0; i < 5; i++)
            {
                if (value > scores[level][i])
                {
                    for (j = 4; j > i; j--) 
                        scores[level][j] = scores[level][j - 1];
                    scores[level][i] = value;
                    i = 5;
                }
            }
        }
    }
    input.close();
}

// Inserts the current score into its difficulty ranking and rewrites the score file.
// It loads rankings, shifts lower entries to insert the score, then writes positive scores for all levels.
void savescore()
{
    int scores[3][5], i, j, level;
    loadscores(scores);
    for (i = 0; i < 5; i++)
    {
        if (score > scores[diff][i])
        {
            for (j = 4; j > i; j--) 
                scores[diff][j] = scores[diff][j - 1];
            scores[diff][i] = score;
            i = 5;
        }
    }
    ofstream output("highscores.txt");
    for (level = 0; level < 3; level++)
        for (i = 0; i < 5; i++)
            if (scores[level][i] > 0) 
                output << level << " " << scores[level][i] << '\n';
    output.close();
}

// Loads and displays the top five scores for each difficulty, then waits for a key.
// It loads rankings, writes each level's five rows at fixed screen positions, and waits for input.
void showscores()
{
    int scores[3][5], level, i;
    char line[30];
    loadscores(scores); ClearScreen();
    writeat(35, 3, "TOP 5 HIGH SCORES");
    writeat(15, 7, "Easy");
    writeat(45, 7, "Medium");
    writeat(75, 7, "Hard");
    for (level = 0; level < 3; level++)
        for (i = 0; i < 5; i++)
        {
            numtext(line, scores[level][i]);
            if (level == 0)
                writeat(15, 9 + i * 2, line);
            else if (level == 1)
                writeat(45, 9 + i * 2, line);
            else
                writeat(75, 9 + i * 2, line);
        }
    writeat(30, 23, "Press any key to return"); waitkey();
}
