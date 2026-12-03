#include <stdio.h>
#include <fstream>
#include "gamegraphics.h"
#include "globalvariables.h"
#include "gamefunctions.h"
#include "scores.h"

// Zeroes the table, reads valid difficulty/distance pairs, and inserts records to keep each level's five longest distances.
void loaddistances(int distances[3][5])
{
    int i, j, level, value;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 5; j++)
            distances[i][j] = 0;
    FILE* input = NULL;
    if (fopen_s(&input, "highscores.txt", "r") == 0 && input != NULL)
    {
        while (fscanf_s(input, "%d %d", &level, &value) == 2)
        {
            if (level >= 0 && level <= 2)
            {
                for (i = 0; i < 5; i++)
                {
                    if (value > distances[level][i])
                    {
                        for (j = 4; j > i; j--)
                            distances[level][j] = distances[level][j - 1];
                        distances[level][i] = value;
                        i = 5;
                    }
                }
            }
        }
        fclose(input);
    }
}

// Loads the top-five tables and returns the greatest saved distance across difficulties, or zero if none exist.
int gethighestdistance()
{
    int distances[3][5], highest = 0;
    loaddistances(distances);
    for (int level = 0; level < 3; level++)
        for (int rank = 0; rank < 5; rank++)
            if (distances[level][rank] > highest)
                highest = distances[level][rank];
    return highest;
}

// Truncates highscores.txt so the next distance-leaderboard load returns zero-filled rankings.
void clearhighdistances()
{
    FILE* output = NULL;
    if (fopen_s(&output, "highscores.txt", "w") == 0 && output != NULL)
        fclose(output);
}

// Inserts the current run's distance in its difficulty ranking, shifts lower entries, and rewrites only positive records.
void savedistance()
{
    int distances[3][5], i, j, level;
    if (dist <= 0 || diff < 0 || diff > 2)
        return;

    loaddistances(distances);
    for (i = 0; i < 5; i++)
    {
        if (dist > distances[diff][i])
        {
            for (j = 4; j > i; j--) 
                distances[diff][j] = distances[diff][j - 1];
            distances[diff][i] = dist;
            i = 5;
        }
    }
    FILE* output = NULL;
    if (fopen_s(&output, "highscores.txt", "w") != 0 || output == NULL)
        return;
    for (level = 0; level < 3; level++)
        for (i = 0; i < 5; i++)
            if (distances[level][i] > 0)
                fprintf_s(output, "%d %d\n", level, distances[level][i]);
    fclose(output);
}

// Loads the top-five distance table, displays it with the themed renderer, and waits for input to return.
void showhighdistances()
{
    int distances[3][5];
    loaddistances(distances);
    drawhighdistances(distances);
    waitkey();
}
