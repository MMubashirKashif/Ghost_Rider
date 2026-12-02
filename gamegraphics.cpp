#include <windows.h>
#include "myconsole.h"
#include "mygraphics.h"
#include "constantvariables.h"
#include "globalvariables.h"
#include "gamefunctions.h"
#include "gamegraphics.h"

void beginframe();
void endframe();
void bufrect(int x1, int y1, int x2, int y2, COLORREF linecolor, COLORREF fillcolor);
void buftext(int x, int y, int ht, const char str[], COLORREF textcolor, COLORREF backcolor);

// Draws the road-themed lobby panel, menu choices, and player bike.
// It renders the road and bike first, then layers a bordered title card and six numbered buttons.
void drawlobby()
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF button = RGB(38, 76, 78);
    const COLORREF gold = RGB(255, 215, 0);

    beginframe();
    drawroad();
    drawbike(lanex[1], 580);

    bufrect(300, 100, 660, 540, gold, panel);
    buftext(333, 122, 38, "2D GHOST RIDER", red, panel);
    bufrect(330, 174, 630, 178, gold, gold);

    bufrect(325, 198, 635, 240, white, yellow);
    buftext(350, 205, 27, "1. PLAY GAME", black, yellow);

    bufrect(325, 250, 635, 292, white, button);
    buftext(350, 257, 27, "2. BUY BIKES", white, button);

    bufrect(325, 302, 635, 344, white, button);
    buftext(350, 309, 27, "3. HIGH SCORES", white, button);

    bufrect(325, 354, 635, 396, white, button);
    buftext(350, 361, 27, "4. SETTINGS", white, button);

    bufrect(325, 406, 635, 448, white, button);
    buftext(350, 413, 27, "5. CREDITS", white, button);

    bufrect(325, 458, 635, 500, white, button);
    buftext(350, 465, 27, "6. EXIT", white, button);
    endframe();
}

// Draws a compact, road-themed pause card over the current game scenery.
// It redraws the road and bike, then overlays a bordered panel with resume and end-game controls.
void drawpausemenu()
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);
    const COLORREF button = RGB(38, 76, 78);

    beginframe();
    drawroad();
    drawcars();
    drawitems();
    drawbike(lanex[bikelane], playery);
    bufrect(285, 165, 675, 475, gold, panel);
    buftext(405, 205, 38, "PAUSED", yellow, panel);
    bufrect(345, 265, 615, 269, gold, gold);
    bufrect(330, 305, 630, 349, white, button);
    buftext(365, 313, 25, "ENTER - RESUME", white, button);
    bufrect(330, 365, 630, 409, white, button);
    buftext(365, 373, 25, "ESC - END GAME", white, button);
    endframe();
}

// Draws a compact, road-themed game-over card with the final run results and choices.
// It redraws the road, formats score and distance, then layers a dark panel with red and gold accents.
void drawgameover(int finalScore, int finalDistance)
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);
    const COLORREF button = RGB(38, 76, 78);
    char scoreLine[80];
    char distanceLine[80];

    makeline(scoreLine, "FINAL SCORE: ", finalScore, "");
    makeline(distanceLine, "DISTANCE: ", finalDistance, " METRES");

    beginframe();
    drawroad();
    drawbike(lanex[1], 580);
    bufrect(285, 125, 675, 515, gold, panel);
    buftext(385, 155, 38, "GAME OVER", red, panel);
    bufrect(345, 210, 615, 214, gold, gold);
    buftext(345, 245, 25, scoreLine, yellow, panel);
    buftext(345, 300, 23, distanceLine, white, panel);

    bufrect(330, 370, 630, 414, white, button);
    buftext(365, 378, 25, "ENTER - MAIN MENU", white, button);
    bufrect(330, 430, 630, 474, white, button);
    buftext(365, 438, 25, "H - HIGH SCORES", white, button);
    endframe();
}

// Draws a themed credits card over the road background.
// It reuses the lobby scenery and bike, then lays out the three names and student IDs.
void drawcredits()
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);

    beginframe();
    drawroad();
    drawbike(lanex[1], 580);
    bufrect(285, 155, 675, 475, gold, panel);
    buftext(415, 180, 36, "CREDITS", red, panel);
    bufrect(345, 225, 615, 229, gold, gold);
    buftext(345, 250, 24, "Muhammad Mubashir (26L-0610)", white, panel);
    buftext(345, 300, 24, "Anas Irfan (26L-0619)", white, panel);
    buftext(345, 350, 24, "Hamza Imran (26L-0599)", white, panel);
    buftext(345, 410, 22, "THANKS FOR RIDING WITH US", yellow, panel);
    buftext(345, 445, 18, "Press any key to return", white, panel);
    endframe();
}

// Shows a bike-shop placeholder without changing the player's bike appearance.
// It reuses the lobby road and displays a short message until the player presses a key.
void drawbikeshop()
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);

    beginframe();
    drawroad();
    drawbike(lanex[1], 580);
    bufrect(285, 185, 675, 455, gold, panel);
    buftext(385, 215, 34, "BIKE GARAGE", red, panel);
    bufrect(345, 265, 615, 269, gold, gold);
    buftext(345, 300, 25, "BIKE CUSTOMIZATION", white, panel);
    buftext(345, 345, 28, "COMING SOON", yellow, panel);
    buftext(345, 405, 18, "Press any key to return", white, panel);
    endframe();
}
HDC backdc = NULL;
HBITMAP backbmp = NULL;
int backWidth = 0, backHeight = 0;
int backbmpWidth = 0, backbmpHeight = 0;

// Creates or resizes the off-screen drawing surface to match the window's client area.
// It maps the fixed game coordinate system onto that native-sized bitmap before drawing begins.
void beginframe()
{
    HWND hwnd = GetConsoleWindow();
    HDC windc = GetDC(hwnd);
    RECT client;
    GetClientRect(hwnd, &client);
    backWidth = client.right;
    backHeight = client.bottom;

    if (backWidth <= 0 || backHeight <= 0)
    {
        ReleaseDC(hwnd, windc);
        return;
    }

    if (backdc == NULL)
        backdc = CreateCompatibleDC(windc);

    if (backbmp == NULL || backbmpWidth != backWidth || backbmpHeight != backHeight)
    {
        HBITMAP newBitmap = CreateCompatibleBitmap(windc, backWidth, backHeight);
        if (newBitmap != NULL)
        {
            SelectObject(backdc, newBitmap);
            if (backbmp != NULL)
                DeleteObject(backbmp);
            backbmp = newBitmap;
            backbmpWidth = backWidth;
            backbmpHeight = backHeight;
        }
    }
    ReleaseDC(hwnd, windc);

    SetMapMode(backdc, MM_ANISOTROPIC);
    SetWindowExtEx(backdc, screenw, screenh, NULL);
    SetViewportExtEx(backdc, backWidth, backHeight, NULL);
}

// Copies the completed off-screen frame to the visible console window.
// It switches the buffer back to pixel coordinates and copies its native-sized pixels directly.
void endframe()
{
    HWND hwnd = GetConsoleWindow();
    HDC windc = GetDC(hwnd);
    SetMapMode(backdc, MM_TEXT);
    BitBlt(windc, 0, 0, backWidth, backHeight, backdc, 0, 0, SRCCOPY);
    ReleaseDC(hwnd, windc);
}

// Draws a filled rectangle into the back buffer using the requested outline and fill colors.
// It selects temporary pen and brush objects, draws the shape, restores prior objects, and deletes them.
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

// Draws a filled ellipse into the back buffer using the requested outline and fill colors.
// It selects temporary pen and brush objects, draws the ellipse, restores prior objects, and deletes them.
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

// Converts narrow text to wide characters, configures its font and colors, then draws it.
// It copies bytes into a bounded wide buffer, sets the font and colors, draws, then restores the font.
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

// Sets the console cursor visibility to the requested state.
// It reads the current cursor settings, changes the visibility flag, and applies the settings.
void showcursor(bool show)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(h, &info);
    info.bVisible = show;
    SetConsoleCursorInfo(h, &info);
}

// Draws a traffic car from a body rectangle, windows, and rear lights.
// It layers the colored body, blue window, and two red tail lights with rectangle calls.
void drawcar(int x, int y, int body)
{
    bufrect(x - 25, y, x + 25, y + 65, black, body);
    bufrect(x - 17, y + 9, x + 17, y + 29, black, RGB(115, 170, 205));
    bufrect(x - 22, y + 45, x - 12, y + 55, black, red);
    bufrect(x + 12, y + 45, x + 22, y + 55, black, red);
}

// Draws the player's motorcycle from wheel, body, handlebar, and headlight shapes.
// It layers ellipses and rectangles around the supplied center coordinates.
void drawbike(int x, int y)
{
    bufellipse(x - 14, y - 34, x + 14, y - 5, white, black);
    bufellipse(x - 14, y + 25, x + 14, y + 55, white, black);
    bufrect(x - 10, y - 27, x + 10, y + 34, black, red);
    bufrect(x - 18, y - 5, x + 18, y + 10, black, RGB(20, 20, 25));
    bufellipse(x - 7, y - 36, x + 7, y - 23, yellow, yellow);
}

// Draws the sky, roadside, road edges, and scrolling lane markers.
// It paints background regions, then positions repeated dashed markers using roadoff.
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

// Draws each active traffic vehicle at its lane position and current vertical coordinate.
// It scans the car array, skips inactive entries, and chooses a drawing style by vehicle type.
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

// Draws active fuel and nitro pickups using their corresponding shapes and colors.
// It scans active items and draws each at its lane coordinate using its type to choose the shape.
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

// Draws score, status, item legend, and control instructions over the road scene.
// It formats current values, converts speed units when needed, then draws text and legend shapes.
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

// Renders one complete game frame into the buffer, then presents it to the window.
// It begins a frame, draws the road and entities plus HUD in order, and displays the finished buffer.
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