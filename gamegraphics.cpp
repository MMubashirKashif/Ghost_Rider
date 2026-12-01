#include <windows.h>
#include "myconsole.h"
#include "mygraphics.h"
#include "constantvariables.h"
#include "globalvariables.h"
#include "gamefunctions.h"
#include "gamegraphics.h"

HDC backdc = NULL;
HBITMAP backbmp = NULL;

void beginframe()
{
    HWND hwnd = GetConsoleWindow();
    HDC windc = GetDC(hwnd);
    if (backdc == NULL)
    {
        backdc = CreateCompatibleDC(windc);
        backbmp = CreateCompatibleBitmap(windc, screenw, screenh);
        SelectObject(backdc, backbmp);
    }
    ReleaseDC(hwnd, windc);
}

void endframe()
{
    HWND hwnd = GetConsoleWindow();
    HDC windc = GetDC(hwnd);
    BitBlt(windc, 0, 0, screenw, screenh, backdc, 0, 0, SRCCOPY);
    ReleaseDC(hwnd, windc);
}

void bufrect(int x1, int y1, int x2, int y2, COLORREF linecolor, COLORREF fillcolor)
{
    HPEN pen = CreatePen(PS_SOLID, 2, linecolor);
    HBRUSH brush = CreateSolidBrush(fillcolor);
    HGDIOBJ oldpen = SelectObject(backdc, pen);
    HGDIOBJ oldbrush = SelectObject(backdc, brush);
    Rectangle(backdc, x1, y1, x2, y2);
    SelectObject(backdc, oldpen);
    SelectObject(backdc, oldbrush);
    DeleteObject(pen);
    DeleteObject(brush);
}

void bufellipse(int x1, int y1, int x2, int y2, COLORREF linecolor, COLORREF fillcolor)
{
    HPEN pen = CreatePen(PS_SOLID, 2, linecolor);
    HBRUSH brush = CreateSolidBrush(fillcolor);
    HGDIOBJ oldpen = SelectObject(backdc, pen);
    HGDIOBJ oldbrush = SelectObject(backdc, brush);
    Ellipse(backdc, x1, y1, x2, y2);
    SelectObject(backdc, oldpen);
    SelectObject(backdc, oldbrush);
    DeleteObject(pen);
    DeleteObject(brush);
}

void buftext(int x, int y, int ht, const char str[], COLORREF textcolor, COLORREF backcolor)
{
    WCHAR wstr[160] = { 0 };
    RECT box;
    HFONT font;
    HGDIOBJ oldfont;
    int i;

    for (i = 0; i < 159 && str[i] != '\0'; i++)
        wstr[i] = (WCHAR)str[i];

    box.left = x;
    box.top = y;
    box.right = screenw;
    box.bottom = y + ht;

    font = CreateFontW(ht, 0, 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS, 1,
        VARIABLE_PITCH, L"Impact");

    oldfont = SelectObject(backdc, font);
    SetTextColor(backdc, textcolor);
    SetBkColor(backdc, backcolor);
    DrawTextW(backdc, wstr, -1, &box, DT_TOP | DT_SINGLELINE | DT_NOCLIP);
    SelectObject(backdc, oldfont);
    DeleteObject(font);
}

void showcursor(bool show)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(h, &info);
    info.bVisible = show;
    SetConsoleCursorInfo(h, &info);
}

void drawcar(int x, int y, int body)
{
    bufrect(x - 25, y, x + 25, y + 65, black, body);
    bufrect(x - 17, y + 9, x + 17, y + 29, black, RGB(115, 170, 205));
    bufrect(x - 22, y + 45, x - 12, y + 55, black, red);
    bufrect(x + 12, y + 45, x + 22, y + 55, black, red);
}

void drawbike(int x, int y)
{
    bufellipse(x - 14, y - 34, x + 14, y - 5, white, black);
    bufellipse(x - 14, y + 25, x + 14, y + 55, white, black);
    bufrect(x - 10, y - 27, x + 10, y + 34, black, red);
    bufrect(x - 18, y - 5, x + 18, y + 10, black, RGB(20, 20, 25));
    bufellipse(x - 7, y - 36, x + 7, y - 23, yellow, yellow);
}

void drawroad()
{
    int i, y;
    int grass = RGB(35, 125, 42), road = RGB(55, 58, 65);
    bufrect(0, 0, screenw, screenh, black, RGB(90, 155, 205));
    bufrect(0, 0, screenw, 105, black, RGB(8, 12, 22));
    bufrect(0, 105, 255, screenh, black, grass);
    bufrect(705, 105, screenw, screenh, black, grass);
    bufrect(255, 105, 705, screenh, white, road);
    bufrect(260, 105, 265, screenh, white, white);
    bufrect(695, 105, 700, screenh, white, white);
    for (i = 0; i < 8; i++)
    {
        y = 105 + ((i * 95 + roadoff) % 760);
        bufrect(405, y, 411, y + 43, yellow, yellow);
        bufrect(555, y, 561, y + 43, yellow, yellow);
    }
}

void drawcars()
{
    int i, x;
    for (i = 0; i < maxcars; i++)
    {
        if (caractive[i] == 1)
        {
            x = lanex[carlane[i]];
            if (cartype[i] == 0)
                drawcar(x, cary[i], carcolor[i]);
            else
            {
                bufrect(x - 30, cary[i], x + 30, cary[i] + 85, black, RGB(190, 110, 25));
                bufrect(x - 20, cary[i] + 9, x + 20, cary[i] + 33, black, RGB(120, 175, 205));
            }
        }
    }
}

void drawitems()
{
    int i, x;
    for (i = 0; i < maxitems; i++)
    {
        if (itemactive[i] == 1)
        {
            x = lanex[itemlane[i]];
            if (itemtype[i] == 0) bufrect(x - 12, itemy[i], x + 12, itemy[i] + 27, white, green);
            else bufellipse(x - 13, itemy[i], x + 13, itemy[i] + 27, white, yellow);
        }
    }
}

void drawhud()
{
    char line[80];
    int shown = speed;
    COLORREF hudback = RGB(8, 12, 22);

    if (unit == 1)
        shown = speed * 621 / 1000;

    makeline(line, "Score = ", score, "");
    buftext(15, 12, 20, line, white, hudback);

    if (unit == 0)
        makeline(line, "Speed = ", shown, " km/h");
    else
        makeline(line, "Speed = ", shown, " mph");
    buftext(220, 12, 20, line, yellow, hudback);

    makeline(line, "Fuel = ", fuel, "%");
    buftext(450, 12, 20, line, green, hudback);

    makeline(line, "Nitro = ", nitro, "%");
    buftext(650, 12, 20, line, yellow, hudback);

    makeline(line, "Distance =  ", dist, " m");
    buftext(15, 48, 18, line, white, hudback);

    if (safetime > 0 || invtime > 0)
        buftext(700, 48, 18, (char*)"Safe Mode", red, hudback);

    bufrect(0, 582, screenw, screenh, hudback, hudback);
    bufrect(0, 582, screenw, 584, RGB(90, 155, 205), RGB(90, 155, 205));

    bufrect(18, 588, 38, 608, white, green);
    buftext(46, 586, 20, (char*)"GREEN SQUARE: FUEL PICKUP", white, hudback);

    bufellipse(320, 588, 340, 608, white, yellow);
    buftext(348, 586, 20, (char*)"YELLOW CIRCLE: NITRO PICKUP", white, hudback);

    buftext(18, 613, 20,
        (char*)"STEER: A/D or Left/Right Arrows     |      ACCELERATE: W/Up Arrow       |       BRAKE: S/Down Arrow     |    N: Nitro       |       ESC: Pause",
        white, hudback);
}

void drawgame()
{
    beginframe();
    drawroad();
    drawcars();
    drawitems();
    drawbike(lanex[bikelane], playery);
    drawhud();
    endframe();
}