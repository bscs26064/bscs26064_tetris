// Roll number: bscs26064
#include "bonus.h"
#include <cstdlib>

Theme getTheme(int index)
{
    Theme t;
    if (index == 1)
    {
        t.bg = {20, 20, 30};
        t.boardBg = {10, 10, 18};
        t.grid = {28, 28, 40};
        t.frame = {90, 90, 110};
        t.label = {200, 200, 220};
        t.value = {255, 255, 255};
        t.hint = {140, 140, 160};
    }
    else if (index == 2)
    {
        t.bg = {40, 14, 22};
        t.boardBg = {58, 20, 30};
        t.grid = {84, 32, 42};
        t.frame = {210, 110, 70};
        t.label = {255, 200, 150};
        t.value = {255, 240, 220};
        t.hint = {200, 140, 110};
    }
    else if (index == 3)
    {
        t.bg = {6, 6, 16};
        t.boardBg = {2, 2, 10};
        t.grid = {40, 8, 70};
        t.frame = {230, 40, 200};
        t.label = {0, 240, 230};
        t.value = {255, 255, 255};
        t.hint = {130, 90, 200};
    }
    else
    {
        t.bg = {5, 32, 36};
        t.boardBg = {8, 48, 52};
        t.grid = {16, 72, 76};
        t.frame = {44, 150, 148};
        t.label = {140, 225, 215};
        t.value = {235, 255, 250};
        t.hint = {95, 160, 158};
    }
    return t;
}

const char *themeName(int index)
{
    if (index == 1)
        return "MIDNIGHT";
    else if (index == 2)
        return "SUNSET";
    else if (index == 3)
        return "NEON";
    else
        return "TEAL";
}

const char *modeName(int mode)
{
    if (mode == MODE_SPRINT)
        return "SPRINT";
    else if (mode == MODE_ULTRA)
        return "ULTRA";
    else if (mode == MODE_SURVIVAL)
        return "SURVIVAL";
    else
        return "CLASSIC";
}

const char *modeGoal(int mode)
{
    if (mode == MODE_SPRINT)
        return "CLEAR 40 LINES";
    else if (mode == MODE_ULTRA)
        return "MAX SCORE IN 2 MIN";
    else if (mode == MODE_SURVIVAL)
        return "RISING GARBAGE ROWS";
    else
        return "ENDLESS";
}

bool modeIsFinished(int mode, int lines, double elapsed)
{
    if (mode == MODE_SPRINT)
    {
        return lines >= SPRINT_LINES;
    }
    if (mode == MODE_ULTRA)
    {
        return elapsed >= ULTRA_SECONDS;
    }
    return false;
}

double garbageInterval(double elapsed)
{
    double interval = 8.0 - elapsed / 20.0;
    if (interval < 2.5)
    {
        interval = 2.5;
    }
    return interval;
}

bool addGarbageRow(int board[ROWS][COLS])
{
    bool fits = true;
    int c = 0;
    while (c < COLS)
    {
        if (board[0][c] != 0)
        {
            fits = false;
        }
        c++;
    }
    int r = 0;
    while (r < ROWS - 1)
    {
        c = 0;
        while (c < COLS)
        {
            board[r][c] = board[r + 1][c];
            c++;
        }
        r++;
    }
    int gap = rand() % COLS;
    c = 0;
    while (c < COLS)
    {
        if (c == gap)
        {
            board[ROWS - 1][c] = 0;
        }
        else
        {
            board[ROWS - 1][c] = 8;
        }
        c++;
    }
    return fits;
}

bool updateRecord(int mode, double value, double &record)
{
    bool better = false;
    if (mode == MODE_SPRINT)
    {
        better = (record <= 0 || value < record);
    }
    else
    {
        better = value > record;
    }
    if (better)
    {
        record = value;
    }
    return better;
}

void formatTime(double seconds, char *text)
{
    if (seconds < 0)
    {
        seconds = 0;
    }
    int total = (int)seconds;
    int minutes = total / 60;
    int secs = total % 60;
    if (minutes > 99)
    {
        minutes = 99;
        secs = 59;
    }
    int i = 0;
    if (minutes >= 10)
    {
        text[i] = (char)('0' + minutes / 10);
        i++;
    }
    text[i] = (char)('0' + minutes % 10);
    i++;
    text[i] = ':';
    i++;
    text[i] = (char)('0' + secs / 10);
    i++;
    text[i] = (char)('0' + secs % 10);
    i++;
    text[i] = '\0';
}

Piece ghostOf(const int board[ROWS][COLS], const Piece &pc)
{
    Piece ghost = pc;
    hardDrop(board, ghost);
    return ghost;
}

void drawGhost(Picture &p, const Piece &ghost, const Theme &t)
{
    Colour c = colourOf(ghost.type);
    Colour dim = {(unsigned char)(c.r / 2), (unsigned char)(c.g / 2), (unsigned char)(c.b / 2)};
    int r = 0;
    while (r < 4)
    {
        int col = 0;
        while (col < 4)
        {
            if (pieceCell(ghost.type, ghost.rot, r, col) == 1)
            {
                int by = ghost.y + r;
                int bx = ghost.x + col;
                if (by >= 0)
                {
                    int px = BOARD_X + bx * CELL;
                    int py = BOARD_Y + by * CELL;
                    fillRect(p, px, py, CELL, CELL, dim);
                    fillRect(p, px + 3, py + 3, CELL - 6, CELL - 6, t.boardBg);
                }
            }
            col++;
        }
        r++;
    }
}

void drawPreview(Picture &p, int type, int x, int y, int w, int h)
{
    if (type < 1 || type > 7)
    {
        return;
    }
    int size = 24;
    int minR = 4;
    int maxR = -1;
    int minC = 4;
    int maxC = -1;
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            if (pieceCell(type, 0, r, c) == 1)
            {
                if (r < minR)
                    minR = r;
                if (r > maxR)
                    maxR = r;
                if (c < minC)
                    minC = c;
                if (c > maxC)
                    maxC = c;
            }
            c++;
        }
        r++;
    }
    int pieceW = (maxC - minC + 1) * size;
    int pieceH = (maxR - minR + 1) * size;
    int startX = x + (w - pieceW) / 2;
    int startY = y + (h - pieceH) / 2;
    r = minR;
    while (r <= maxR)
    {
        int c = minC;
        while (c <= maxC)
        {
            if (pieceCell(type, 0, r, c) == 1)
            {
                drawBlockSized(p, startX + (c - minC) * size, startY + (r - minR) * size, size, colourOf(type));
            }
            c++;
        }
        r++;
    }
}

bool holdPiece(Piece &cur, int &holdType, bool &holdUsed, int &nextType, Bag &bag)
{
    if (holdUsed)
    {
        return false;
    }
    int oldType = cur.type;
    if (holdType == 0)
    {
        cur = spawnPiece(nextType);
        nextType = takeFromBag(bag);
    }
    else
    {
        cur = spawnPiece(holdType);
    }
    holdType = oldType;
    holdUsed = true;
    return true;
}