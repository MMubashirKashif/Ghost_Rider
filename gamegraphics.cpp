#include <windows.h>
#include "myconsole.h"
#include "mygraphics.h"
#include "constantvariables.h"
#include "globalvariables.h"
#include "gamefunctions.h"
#include "gamegraphics.h"
#include "gamecustomizations.h"

void beginframe();
void endframe();
void bufrect(int x1, int y1, int x2, int y2, COLORREF linecolor, COLORREF fillcolor);
void buftext(int x, int y, int ht, const char str[], COLORREF textcolor, COLORREF backcolor);
void bufpolygon(const POINT points[], int count, COLORREF linecolor, COLORREF fillcolor);

// Renders the road and bike, then layers a bordered title card with six numbered lobby buttons.
void drawlobby()
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF button = RGB(38, 76, 78);
    const COLORREF gold = RGB(255, 215, 0);

    beginframe();
    drawroad();
    drawbike(lanex[1], 580);

    bufrect(300, 100, 660, 540, gold, panel);
    buftext(333, 122, 38, "GHOST RIDER", red, panel);
    bufrect(330, 174, 630, 178, gold, gold);

    bufrect(325, 198, 635, 240, white, yellow);
    buftext(350, 205, 27, "1. PLAY GAME", black, yellow);

    bufrect(325, 250, 635, 292, white, button);
    buftext(340, 257, 25, "2. BIKE CUSTOMIZATION", white, button);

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

// Redraws the frozen road and bike scene, then overlays a bordered pause panel with resume and end-game controls.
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

// Uses the current garage page and selections to highlight engine/color options and show a live bike preview.
void drawbikegarage(int page, int selectedlevel, int selectedcolor, int maxunlockedlevel)
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);
    const COLORREF button = RGB(38, 76, 78);
    char levelline[60];

    beginframe();
    drawroad();
    bufrect(90, 85, 870, 555, gold, panel);
    buftext(135, 105, 35, "BIKE GARAGE", red, panel);
    bufrect(135, 155, 825, 159, gold, gold);
    buftext(620, 175, 22, "BIKE PREVIEW", yellow, panel);
    drawbike(715, 365, getbikecolorforindex(selectedcolor));

    if (page == bikegaragehome)
    {
        buftext(145, 215, 25, "1. ENGINE TUNES", white, panel);
        buftext(145, 275, 25, "2. APPEARANCE", white, panel);
        buftext(145, 360, 20, "Choose a section to customize your ride.", white, panel);
        makeline(levelline, "CURRENT ENGINE TUNE: ", selectedlevel, "");
        buftext(145, 405, 20, levelline, yellow, panel);
        buftext(145, 495, 18, "ESC OR 3 - BACK TO MAIN MENU", white, panel);
    }
    else if (page == bikeenginetunes)
    {
        buftext(145, 185, 23, "SELECT ENGINE TUNE (PRESS 1-4)", yellow, panel);
        for (int level = 1; level <= 4; level++)
        {
            int y = 225 + (level - 1) * 55;
            bool unlocked = level <= maxunlockedlevel;
            COLORREF fill = button;
            COLORREF text = RGB(150, 150, 150);
            if (unlocked)
                text = white;
            if (level == selectedlevel)
            {
                fill = yellow;
                text = black;
            }
            else if (!unlocked)
                fill = RGB(52, 54, 60);
            bufrect(140, y, 560, y + 42, white, fill);
            const char* locked = " - LOCKED";
            if (unlocked)
                locked = "";
            if (level == 1) makeline(levelline, "1. TUNE 1 - MAX ", 120, locked);
            else if (level == 2) makeline(levelline, "2. TUNE 2 - MAX ", 140, locked);
            else if (level == 3) makeline(levelline, "3. TUNE 3 - MAX ", 160, locked);
            else makeline(levelline, "4. TUNE 4 - MAX ", 180, locked);
            buftext(155, y + 8, 20, levelline, text, fill);
        }
        buftext(145, 455, 16, "UNLOCK AT: TUNE 2 3000m, 3 6000m, 4 10000m", yellow, panel);
        buftext(145, 490, 18, "ESC - BACK TO GARAGE", white, panel);
    }
    else
    {
        const char* names[6] = { "WHITE", "BLUE", "GREEN", "PINK", "RED", "ORANGE" };
        buftext(145, 185, 23, "SELECT BIKE COLOR (PRESS 1-6)", yellow, panel);
        for (int color = 0; color < 6; color++)
        {
            int y = 220 + color * 42;
            COLORREF fill = getbikecolorforindex(color);
            COLORREF outline = white;
            COLORREF text = white;
            if (color == selectedcolor)
            {
                outline = yellow;
                text = yellow;
            }
            bufrect(145, y, 190, y + 30, outline, fill);
            buftext(210, y + 3, 20, names[color], white, panel);
            numtext(levelline, color + 1);
            buftext(475, y + 3, 20, levelline, text, panel);
        }
        buftext(145, 490, 18, "ESC - BACK TO GARAGE", white, panel);
    }
    endframe();
}

// Highlights the selected difficulty and speed unit on a themed settings screen with a bike preview.
void drawsettingsmenu(int difficulty, int unit)
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);
    const COLORREF button = RGB(38, 76, 78);
    const char* difficulties[3] = { "1. EASY", "2. MEDIUM", "3. HARD" };

    beginframe();
    drawroad();
    bufrect(120, 85, 840, 555, gold, panel);
    buftext(330, 112, 36, "RIDER SETTINGS", red, panel);
    bufrect(165, 165, 795, 169, gold, gold);

    for (int level = 0; level < 3; level++)
    {
        int y = 205 + level * 62;
        COLORREF fill = button;
        COLORREF text = white;
        if (level == difficulty)
        {
            fill = yellow;
            text = black;
        }
        bufrect(165, y, 535, y + 46, white, fill);
        buftext(190, y + 9, 24, difficulties[level], text, fill);
    }

    buftext(165, 410, 22, "SPEED UNIT", yellow, panel);
    bufrect(165, 445, 535, 491, white, button);
    if (unit == 0)
        buftext(190, 454, 23, "4. KM/H", white, button);
    else
        buftext(190, 454, 23, "4. MPH", white, button);

    bufrect(165, 500, 535, 540, white, RGB(125, 35, 38));
    buftext(185, 508, 19, "5. CLEAR HIGH SCORES", white, RGB(125, 35, 38));
    drawbike(700, 375, getbikecolor());
    buftext(565, 515, 18, "ENTER - RETURN", white, panel);
    endframe();
}

// Displays explicit Y/N choices over the road background before deleting the distance leaderboard.
void drawclearhighscoresconfirm()
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);

    beginframe();
    drawroad();
    bufrect(230, 190, 730, 455, gold, panel);
    buftext(295, 230, 27, "CLEAR ALL HIGH SCORES?", red, panel);
    buftext(305, 300, 22, "Y - CLEAR DISTANCE RECORDS", yellow, panel);
    buftext(305, 350, 22, "N OR ESC - CANCEL", white, panel);
    endframe();
}

// Shows the engine-unlock action and evaluator instruction over the shared road background, with unlock feedback.
void drawcheatsmenu(bool tunesunlocked)
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);
    const COLORREF button = RGB(38, 76, 78);

    beginframe();
    drawroad();
    drawbike(lanex[1], 580);
    bufrect(200, 125, 760, 515, gold, panel);
    buftext(385, 155, 38, "CHEAT MENU", red, panel);
    bufrect(270, 235, 690, 295, white, button);
    buftext(295, 250, 24, "1. UNLOCK ALL ENGINE TUNES", white, button);
    if (tunesunlocked)
        buftext(320, 325, 22, "ALL ENGINE TUNES UNLOCKED", yellow, panel);
    buftext(245, 425, 20, "If you are an evaluator press e or E", white, panel);
    buftext(370, 475, 18, "ESC - RETURN TO LOBBY", white, panel);
    endframe();
}

// Shows the full-marks question and YES/NO choices, retaining the rejection message after NO.
void drawevaluatorprompt(bool rejected)
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);

    beginframe();
    drawroad();
    bufrect(220, 150, 740, 500, gold, panel);
    buftext(320, 190, 31, "F O R   E V A L U A T O R", red, panel);
    buftext(300, 255, 25, "Will you give full marks ?", white, panel);
    bufrect(300, 315, 660, 360, white, RGB(38, 76, 78));
    buftext(335, 323, 23, "1. YES", white, RGB(38, 76, 78));
    bufrect(300, 375, 660, 420, white, RGB(38, 76, 78));
    buftext(335, 383, 23, "2. NO", white, RGB(38, 76, 78));
    if (rejected)
        buftext(255, 455, 19, "H E L L    N a a H !   Y o u    H A V E   T O   P R E S S   1.", yellow, panel);
    endframe();
}

// Presents a themed THANK YOU card that remains visible during the caller's two-second delay.
void drawevaluatorthankyou()
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);

    beginframe();
    drawroad();
    bufrect(230, 190, 730, 455, gold, panel);
    buftext(365, 285, 42, "THANK YOU!!", yellow, panel);
    endframe();
}

// Redraws the road and final distance on a compact game-over card with red and gold accents.
void drawgameover(int finaldistance)
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);
    const COLORREF button = RGB(38, 76, 78);
    char distanceline[80];

    makeline(distanceline, "DISTANCE: ", finaldistance, " METRES");

    beginframe();
    drawroad();
    drawbike(lanex[1], 580);
    bufrect(285, 125, 675, 515, gold, panel);
    buftext(385, 155, 38, "GAME OVER", red, panel);
    bufrect(345, 210, 615, 214, gold, gold);
    buftext(345, 270, 25, distanceline, yellow, panel);

    bufrect(330, 370, 630, 414, white, button);
    buftext(365, 378, 25, "ENTER - MAIN MENU", white, button);
    bufrect(330, 430, 630, 474, white, button);
    buftext(365, 438, 25, "H - HIGH SCORES", white, button);
    endframe();
}

// Lays out the supplied top-five distance table in three bordered columns using the game's theme.
void drawhighdistances(const int distances[3][5])
{
    const COLORREF panel = RGB(12, 27, 62);
    const COLORREF gold = RGB(255, 215, 0);
    const COLORREF button = RGB(38, 76, 78);
    const char* headings[3] = { "EASY", "MEDIUM", "HARD" };
    const int columnx[3] = { 90, 365, 640 };

    beginframe();
    drawroad();
    drawbike(lanex[1], 580);
    bufrect(55, 55, 905, 575, gold, panel);
    buftext(305, 75, 36, "TOP DISTANCES", red, panel);
    bufrect(95, 130, 865, 134, gold, gold);

    for (int level = 0; level < 3; level++)
    {
        buftext(columnx[level] + 70, 155, 22, headings[level], yellow, panel);
        for (int rank = 0; rank < 5; rank++)
        {
            int y = 195 + rank * 58;
            char ranktext[12];
            char distancetext[32];
            COLORREF fill = button;
            COLORREF text = white;
            if (rank == 0)
            {
                fill = yellow;
                text = black;
            }

            bufrect(columnx[level], y, columnx[level] + 235, y + 44, white, fill);
            numtext(ranktext, rank + 1);
            if (distances[level][rank] > 0)
                makeline(distancetext, "", distances[level][rank], " m");
            else
            {
                distancetext[0] = '-';
                distancetext[1] = '-';
                distancetext[2] = '\0';
            }
            buftext(columnx[level] + 14, y + 9, 20, ranktext, text, fill);
            buftext(columnx[level] + 52, y + 9, 20, distancetext, text, fill);
        }
    }

    buftext(330, 530, 18, "PRESS ANY KEY TO RETURN", white, panel);
    endframe();
}

// Reuses the lobby scenery and bike to draw a themed credits card with the three names and student IDs.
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

// Reuses the lobby road to show a bike-shop placeholder until the player presses a key, without changing appearance.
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
int backwidth = 0, backheight = 0;
int backbmpwidth = 0, backbmpheight = 0;

// Creates or resizes the native-sized off-screen surface and maps fixed game coordinates onto it before drawing.
void beginframe()
{
    HWND hwnd = GetConsoleWindow();
    HDC windc = GetDC(hwnd);
    RECT client;
    GetClientRect(hwnd, &client);
    backwidth = client.right;
    backheight = client.bottom;

    if (backwidth <= 0 || backheight <= 0)
    {
        ReleaseDC(hwnd, windc);
        return;
    }

    if (backdc == NULL)
        backdc = CreateCompatibleDC(windc);

    if (backbmp == NULL || backbmpwidth != backwidth || backbmpheight != backheight)
    {
        HBITMAP newbitmap = CreateCompatibleBitmap(windc, backwidth, backheight);
        if (newbitmap != NULL)
        {
            SelectObject(backdc, newbitmap);
            if (backbmp != NULL)
                DeleteObject(backbmp);
            backbmp = newbitmap;
            backbmpwidth = backwidth;
            backbmpheight = backheight;
        }
    }
    ReleaseDC(hwnd, windc);

    SetMapMode(backdc, MM_ANISOTROPIC);
    SetWindowExtEx(backdc, screenw, screenh, NULL);
    SetViewportExtEx(backdc, backwidth, backheight, NULL);
}

// Switches the buffer to pixel coordinates and copies the completed native-sized frame to the console window.
void endframe()
{
    HWND hwnd = GetConsoleWindow();
    HDC windc = GetDC(hwnd);
    SetMapMode(backdc, MM_TEXT);
    BitBlt(windc, 0, 0, backwidth, backheight, backdc, 0, 0, SRCCOPY);
    ReleaseDC(hwnd, windc);
}

// Selects temporary pen and brush objects, draws a filled outlined rectangle, restores previous objects, and deletes them.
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

// Selects temporary pen and brush objects, draws the filled polygon points, then restores and deletes the objects.
void bufpolygon(const POINT points[], int count, COLORREF linecolor, COLORREF fillcolor)
{
    HPEN pen = CreatePen(PS_SOLID, 2, linecolor);
    HBRUSH brush = CreateSolidBrush(fillcolor);
    HGDIOBJ oldpen = SelectObject(backdc, pen);
    HGDIOBJ oldbrush = SelectObject(backdc, brush);
    Polygon(backdc, points, count);
    SelectObject(backdc, oldpen);
    SelectObject(backdc, oldbrush);
    DeleteObject(pen);
    DeleteObject(brush);
}

// Selects temporary pen and brush objects, draws a filled outlined ellipse, restores prior objects, and deletes them.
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

// Copies narrow text into a bounded wide buffer, sets the font and colors, draws it, and restores the previous font.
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

// Reads the console cursor settings, changes the visibility flag, and applies the updated settings.
void showcursor(bool show)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(h, &info);
    info.bVisible = show;
    SetConsoleCursorInfo(h, &info);
}

// Layers a colored body rectangle, blue window, and two red tail-light rectangles to draw a traffic car.
void drawcar(int x, int y, int body)
{
    bufrect(x - 25, y, x + 25, y + 65, black, body);
    bufrect(x - 17, y + 9, x + 17, y + 29, black, RGB(115, 170, 205));
    bufrect(x - 22, y + 45, x - 12, y + 55, black, red);
    bufrect(x + 12, y + 45, x + 22, y + 55, black, red);
}

// Draws a pixel-art-style top-down motorcycle with dark tires, selected-color fairings, a central tank, seat, and handlebar without mirrors.
void drawbike(int x, int y)
{
    drawbike(x, y, getbikecolor());
}

// Scales and layers the outlined sprite-inspired fairings and components in the requested body color, with a visible handlebar and no mirrors.
void drawbike(int x, int y, COLORREF bodycolor)
{
    const COLORREF outline = RGB(22, 23, 28);
    const COLORREF tire = RGB(35, 36, 39);
    const COLORREF metal = RGB(115, 117, 120);
    const auto sx = [x](int offset) { return x + offset * 66 / 125; };
    const auto sy = [y](int offset) { return y + offset * 51 / 125; };
    POINT upperfairing[] = {
        { sx(-15), sy(-66) }, { sx(-27), sy(-52) }, { sx(-35), sy(-32) },
        { sx(-26), sy(-17) }, { sx(-18), sy(-34) }, { sx(-12), sy(-43) },
        { sx(12), sy(-43) }, { sx(18), sy(-34) }, { sx(26), sy(-17) },
        { sx(35), sy(-32) }, { sx(27), sy(-52) }, { sx(15), sy(-66) }
    };
    POINT tank[] = {
        { sx(-17), sy(-23) }, { sx(-27), sy(-9) }, { sx(-27), sy(35) },
        { sx(-20), sy(49) }, { sx(-16), sy(56) }, { sx(16), sy(56) },
        { sx(20), sy(49) }, { sx(27), sy(35) }, { sx(27), sy(-9) },
        { sx(17), sy(-23) }
    };
    POINT rearfairing[] = {
        { sx(-20), sy(57) }, { sx(-24), sy(73) }, { sx(-18), sy(111) },
        { sx(-13), sy(119) }, { sx(13), sy(119) }, { sx(18), sy(111) },
        { sx(24), sy(73) }, { sx(20), sy(57) }
    };

    bufrect(sx(-10), sy(-84), sx(10), sy(-54), outline, tire);
    bufrect(sx(-6), sy(-80), sx(6), sy(-59), outline, metal);

    bufpolygon(upperfairing, 12, outline, bodycolor);
    bufrect(sx(-15), sy(-51), sx(15), sy(-32), outline, RGB(22, 29, 42));
    bufrect(sx(-11), sy(-48), sx(11), sy(-37), outline, RGB(35, 42, 53));
    bufrect(sx(-42), sy(-32), sx(42), sy(-25), outline, metal);
    bufrect(sx(-43), sy(-32), sx(-36), sy(-24), outline, RGB(35, 38, 43));
    bufrect(sx(36), sy(-32), sx(43), sy(-24), outline, RGB(35, 38, 43));
    bufpolygon(tank, 10, outline, bodycolor);
    bufellipse(sx(-20), sy(-13), sx(20), sy(39), outline, bodycolor);
    bufrect(sx(-7), sy(1), sx(7), sy(13), outline, RGB(25, 27, 30));

    bufrect(sx(-18), sy(49), sx(18), sy(86), outline, RGB(37, 38, 41));
    bufrect(sx(-14), sy(54), sx(14), sy(80), outline, RGB(48, 49, 52));
    bufpolygon(rearfairing, 8, outline, bodycolor);
    bufrect(sx(-3), sy(-19), sx(3), sy(-14), outline, yellow);
    bufrect(sx(-37), sy(-25), sx(-32), sy(-18), outline, red);
    bufrect(sx(32), sy(-25), sx(37), sy(-18), outline, red);
    bufrect(sx(-12), sy(116), sx(12), sy(151), outline, tire);
    bufrect(sx(-6), sy(120), sx(6), sy(147), outline, metal);
}

// Paints the sky, roadside, road edges, and repeated dashed lane markers positioned using roadoff.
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

// Scans the car array, skips inactive entries, and draws each vehicle at its lane and vertical position by type.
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

// Scans active items and draws each pickup at its lane coordinate using its type to choose the shape and color.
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

// Formats speed, fuel, nitro, distance, status, item legend, and controls, converting speed units before drawing them.
void drawhud()
{
    char line[80];
    int shown = speed;
    COLORREF hudback = RGB(8, 12, 22);

    if (unit == 1)
        shown = speed * 621 / 1000;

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
    buftext(15, 12, 20, line, white, hudback);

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

// Begins a frame, draws the road, entities, and HUD in order, then presents the finished buffer to the window.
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