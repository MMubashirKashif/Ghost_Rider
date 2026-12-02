#ifndef funcguard
#define funcguard

void numtext(char text[], int value);
void makeline(char line[], const char first[], int number, const char last[]);
void writeat(int x, int y, const char text[]);
void waitkey();
void lobbysound();
void stoplobbysound();
void nitrosound();
void losingsound();
void clearobjs();
void initgame();
void checkcrash();
void updatefuel();
void updategame(int key);
void playgame();
void pickupsound();
void lessnitrosound();

#endif
