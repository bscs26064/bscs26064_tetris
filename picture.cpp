// Roll number: bscs26064
#include "picture.h"
#include <cstdlib>

void fillRect(Picture &p, int x, int y, int w, int h, Colour c)
{
    int row = y;
    while (row < y + h)
    {
        int col = x;
        while (col < x + w)
        {
            if (row >= 0 && row < p.H && col >= 0 && col < p.W)
            {
                p.pic[row][col][0] = c.r;
                p.pic[row][col][1] = c.g;
                p.pic[row][col][2] = c.b;
            }
            col++;
        }
        row++;
    }
}

Colour colourOf(int id)
{
    if (id == 1)
        return {0, 220, 220};
    else if (id == 2)
        return {240, 220, 0};
    else if (id == 3)
        return {170, 0, 220};
    else if (id == 4)
        return {0, 200, 0};
    else if (id == 5)
        return {230, 30, 30};
    else if (id == 6)
        return {30, 60, 230};
    else if (id == 7)
        return {245, 140, 0};
    else
        return {0, 0, 0};
}

void drawBlock(Picture &p, int px, int py, Colour c)
{
    drawBlockSized(p, px, py, CELL, c);
}

void drawBoard(Picture &p, const int board[ROWS][COLS])
{
    int w = COLS * CELL;
    int h = ROWS * CELL;
    fillRect(p, BOARD_X - 4, BOARD_Y - 4, w + 8, h + 8, {90, 90, 110});
    fillRect(p, BOARD_X, BOARD_Y, w, h, {10, 10, 18});

    int c = 1;
    while (c < COLS)
    {
        fillRect(p, BOARD_X + c * CELL, BOARD_Y, 1, h, {28, 28, 40});
        c++;
    }
    int r = 1;
    while (r < ROWS)
    {
        fillRect(p, BOARD_X, BOARD_Y + r * CELL, w, 1, {28, 28, 40});
        r++;
    }

    r = 0;
    while (r < ROWS)
    {
        c = 0;
        while (c < COLS)
        {
            if (board[r][c] != 0)
            {
                drawBlock(p, BOARD_X + c * CELL, BOARD_Y + r * CELL, colourOf(board[r][c]));
            }
            c++;
        }
        r++;
    }
}

static int shapes[8][4][4][4];

static void rotateClockwise(int from[4][4], int to[4][4], int n)
{
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            to[r][c] = 0;
            if (r < n && c < n)
            {
                to[r][c] = from[n - 1 - c][r];
            }
            c++;
        }
        r++;
    }
}

void initPieces()
{
    int t = 1;
    while (t <= 7)
    {
        const char *rows[4];
        if (t == 1)
        {
            rows[0] = "....";
            rows[1] = "####";
            rows[2] = "....";
            rows[3] = "....";
        }
        else if (t == 2)
        {
            rows[0] = ".##.";
            rows[1] = ".##.";
            rows[2] = "....";
            rows[3] = "....";
        }
        else if (t == 3)
        {
            rows[0] = ".#..";
            rows[1] = "###.";
            rows[2] = "....";
            rows[3] = "....";
        }
        else if (t == 4)
        {
            rows[0] = ".##.";
            rows[1] = "##..";
            rows[2] = "....";
            rows[3] = "....";
        }
        else if (t == 5)
        {
            rows[0] = "##..";
            rows[1] = ".##.";
            rows[2] = "....";
            rows[3] = "....";
        }
        else if (t == 6)
        {
            rows[0] = "#...";
            rows[1] = "###.";
            rows[2] = "....";
            rows[3] = "....";
        }
        else
        {
            rows[0] = "..#.";
            rows[1] = "###.";
            rows[2] = "....";
            rows[3] = "....";
        }
        int r = 0;
        while (r < 4)
        {
            int c = 0;
            while (c < 4)
            {
                if (rows[r][c] == '#')
                    shapes[t][0][r][c] = 1;
                else
                    shapes[t][0][r][c] = 0;
                c++;
            }
            r++;
        }
        int n = 3;
        if (t == 1)
            n = 4;
        int rot = 1;
        while (rot < 4)
        {
            if (t == 2)
            {
                r = 0;
                while (r < 4)
                {
                    int c = 0;
                    while (c < 4)
                    {
                        shapes[t][rot][r][c] = shapes[t][0][r][c];
                        c++;
                    }
                    r++;
                }
            }
            else
            {
                rotateClockwise(shapes[t][rot - 1], shapes[t][rot], n);
            }
            rot++;
        }
        t++;
    }
}

int pieceCell(int type, int rot, int r, int c)
{
    return shapes[type][rot][r][c];
}

void drawPiece(Picture &p, const Piece &pc)
{
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            if (pieceCell(pc.type, pc.rot, r, c) == 1)
            {
                int by = pc.y + r;
                int bx = pc.x + c;
                if (by >= 0)
                {
                    drawBlock(p, BOARD_X + bx * CELL, BOARD_Y + by * CELL, colourOf(pc.type));
                }
            }
            c++;
        }
        r++;
    }
}

bool collides(const int board[ROWS][COLS], const Piece &pc)
{
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            if (pieceCell(pc.type, pc.rot, r, c) == 1)
            {
                int bx = pc.x + c;
                int by = pc.y + r;
                if (bx < 0 || bx >= COLS || by >= ROWS)
                {
                    return true;
                }
                if (by >= 0 && board[by][bx] != 0)
                {
                    return true;
                }
            }
            c++;
        }
        r++;
    }
    return false;
}

bool tryMove(const int board[ROWS][COLS], Piece &pc, int dx, int dy)
{
    Piece moved = pc;
    moved.x = moved.x + dx;
    moved.y = moved.y + dy;
    if (collides(board, moved))
    {
        return false;
    }
    pc = moved;
    return true;
}

bool timeUp(double now, double &nextTime, double interval)
{
    if (now >= nextTime)
    {
        nextTime = now + interval;
        return true;
    }
    return false;
}

bool keyRepeat(bool down, bool pressed, double now, double &nextTime, double firstDelay, double interval)
{
    if (pressed)
    {
        nextTime = now + firstDelay;
        return true;
    }
    if (down && now >= nextTime)
    {
        nextTime = now + interval;
        return true;
    }
    return false;
}

static void fillBag(Bag &bag)
{
    int i = 0;
    while (i < 7)
    {
        bag.items[i] = i + 1;
        i++;
    }
    i = 6;
    while (i > 0)
    {
        int j = rand() % (i + 1);
        int temp = bag.items[i];
        bag.items[i] = bag.items[j];
        bag.items[j] = temp;
        i--;
    }
    bag.pos = 0;
}

void resetBag(Bag &bag)
{
    bag.pos = 7;
}

int takeFromBag(Bag &bag)
{
    if (bag.pos >= 7)
    {
        fillBag(bag);
    }
    int type = bag.items[bag.pos];
    bag.pos++;
    return type;
}

Piece spawnPiece(int type)
{
    Piece pc;
    pc.type = type;
    pc.rot = 0;
    pc.x = 3;
    pc.y = 0;
    if (type == 1)
    {
        pc.y = -1;
    }
    return pc;
}

bool isGrounded(const int board[ROWS][COLS], const Piece &pc)
{
    Piece below = pc;
    below.y = below.y + 1;
    return collides(board, below);
}

void lockPiece(int board[ROWS][COLS], const Piece &pc)
{
    int r = 0;
    while (r < 4)
    {
        int c = 0;
        while (c < 4)
        {
            if (pieceCell(pc.type, pc.rot, r, c) == 1)
            {
                int bx = pc.x + c;
                int by = pc.y + r;
                if (by >= 0 && by < ROWS && bx >= 0 && bx < COLS)
                {
                    board[by][bx] = pc.type;
                }
            }
            c++;
        }
        r++;
    }
}

void clearBoard(int board[ROWS][COLS])
{
    int r = 0;
    while (r < ROWS)
    {
        int c = 0;
        while (c < COLS)
        {
            board[r][c] = 0;
            c++;
        }
        r++;
    }
}

bool tryRotate(const int board[ROWS][COLS], Piece &pc, int direction)
{
    const int kickX[9] = {0, -1, 1, -2, 2, 0, -1, 1, 0};
    const int kickY[9] = {0, 0, 0, 0, 0, -1, -1, -1, -2};

    Piece turned = pc;
    if (direction >= 0)
    {
        turned.rot = (pc.rot + 1) % 4;
    }
    else
    {
        turned.rot = (pc.rot + 3) % 4;
    }

    int i = 0;
    while (i < 9)
    {
        Piece attempt = turned;
        attempt.x = turned.x + kickX[i];
        attempt.y = turned.y + kickY[i];
        if (!collides(board, attempt))
        {
            pc = attempt;
            return true;
        }
        i++;
    }
    return false;
}

int findFullRows(const int board[ROWS][COLS], int rows[4])
{
    int count = 0;
    int r = 0;
    while (r < ROWS)
    {
        bool full = true;
        int c = 0;
        while (c < COLS)
        {
            if (board[r][c] == 0)
            {
                full = false;
            }
            c++;
        }
        if (full && count < 4)
        {
            rows[count] = r;
            count++;
        }
        r++;
    }
    return count;
}

int clearFullRows(int board[ROWS][COLS])
{
    int dst = ROWS - 1;
    int src = ROWS - 1;
    while (src >= 0)
    {
        bool full = true;
        int c = 0;
        while (c < COLS)
        {
            if (board[src][c] == 0)
            {
                full = false;
            }
            c++;
        }
        if (!full)
        {
            c = 0;
            while (c < COLS)
            {
                board[dst][c] = board[src][c];
                c++;
            }
            dst--;
        }
        src--;
    }
    int removed = dst + 1;
    while (dst >= 0)
    {
        int c = 0;
        while (c < COLS)
        {
            board[dst][c] = 0;
            c++;
        }
        dst--;
    }
    return removed;
}

void drawFlashRows(Picture &p, const int rows[4], int count)
{
    int i = 0;
    while (i < count)
    {
        fillRect(p, BOARD_X, BOARD_Y + rows[i] * CELL, COLS * CELL, CELL, {255, 255, 255});
        i++;
    }
}

int lineScore(int linesCleared, int level)
{
    int base = 0;
    if (linesCleared == 1)
        base = 100;
    else if (linesCleared == 2)
        base = 300;
    else if (linesCleared == 3)
        base = 500;
    else if (linesCleared >= 4)
        base = 800;
    return base * level;
}

int levelFor(int totalLines)
{
    return totalLines / 10 + 1;
}

double fallIntervalFor(int level)
{
    double interval = 0.8;
    int i = 1;
    while (i < level)
    {
        interval = interval * 0.85;
        i++;
    }
    if (interval < 0.05)
    {
        interval = 0.05;
    }
    return interval;
}

static const char *FONT[38][5] = {
    {"###", "#.#", "#.#", "#.#", "###"},
    {".#.", "##.", ".#.", ".#.", "###"},
    {"###", "..#", "###", "#..", "###"},
    {"###", "..#", "###", "..#", "###"},
    {"#.#", "#.#", "###", "..#", "..#"},
    {"###", "#..", "###", "..#", "###"},
    {"###", "#..", "###", "#.#", "###"},
    {"###", "..#", ".#.", ".#.", ".#."},
    {"###", "#.#", "###", "#.#", "###"},
    {"###", "#.#", "###", "..#", "###"},
    {".#.", "#.#", "###", "#.#", "#.#"},
    {"##.", "#.#", "##.", "#.#", "##."},
    {".##", "#..", "#..", "#..", ".##"},
    {"##.", "#.#", "#.#", "#.#", "##."},
    {"###", "#..", "##.", "#..", "###"},
    {"###", "#..", "##.", "#..", "#.."},
    {".##", "#..", "#.#", "#.#", ".##"},
    {"#.#", "#.#", "###", "#.#", "#.#"},
    {"###", ".#.", ".#.", ".#.", "###"},
    {"..#", "..#", "..#", "#.#", ".#."},
    {"#.#", "#.#", "##.", "#.#", "#.#"},
    {"#..", "#..", "#..", "#..", "###"},
    {"#.#", "###", "###", "#.#", "#.#"},
    {"##.", "#.#", "#.#", "#.#", "#.#"},
    {"###", "#.#", "#.#", "#.#", "###"},
    {"###", "#.#", "###", "#..", "#.."},
    {"###", "#.#", "#.#", "###", "..#"},
    {"##.", "#.#", "##.", "#.#", "#.#"},
    {".##", "#..", ".#.", "..#", "##."},
    {"###", ".#.", ".#.", ".#.", ".#."},
    {"#.#", "#.#", "#.#", "#.#", "###"},
    {"#.#", "#.#", "#.#", "#.#", ".#."},
    {"#.#", "#.#", "###", "###", "#.#"},
    {"#.#", "#.#", ".#.", "#.#", "#.#"},
    {"#.#", "#.#", ".#.", ".#.", ".#."},
    {"###", "..#", ".#.", "#..", "###"},
    {"...", ".#.", "...", ".#.", "..."},
    {"...", "...", "###", "...", "..."}};

static int glyphIndex(char ch)
{
    if (ch >= '0' && ch <= '9')
        return ch - '0';
    if (ch >= 'A' && ch <= 'Z')
        return 10 + (ch - 'A');
    if (ch >= 'a' && ch <= 'z')
        return 10 + (ch - 'a');
    if (ch == ':')
        return 36;
    if (ch == '-')
        return 37;
    return -1;
}

int textWidth(const char *text, int scale)
{
    int count = 0;
    while (text[count] != '\0')
    {
        count++;
    }
    if (count == 0)
    {
        return 0;
    }
    return count * 4 * scale - scale;
}

void drawText(Picture &p, int x, int y, const char *text, int scale, Colour c)
{
    int i = 0;
    while (text[i] != '\0')
    {
        int g = glyphIndex(text[i]);
        if (g >= 0)
        {
            int r = 0;
            while (r < 5)
            {
                int col = 0;
                while (col < 3)
                {
                    if (FONT[g][r][col] == '#')
                    {
                        fillRect(p, x + (i * 4 + col) * scale, y + r * scale, scale, scale, c);
                    }
                    col++;
                }
                r++;
            }
        }
        i++;
    }
}

void drawNumber(Picture &p, int x, int y, int value, int scale, Colour c)
{
    char text[16];
    int len = 0;
    if (value < 0)
    {
        value = 0;
    }
    if (value == 0)
    {
        text[0] = '0';
        len = 1;
    }
    else
    {
        char reversed[16];
        int n = 0;
        while (value > 0 && n < 15)
        {
            reversed[n] = (char)('0' + value % 10);
            value = value / 10;
            n++;
        }
        while (n > 0)
        {
            n--;
            text[len] = reversed[n];
            len++;
        }
    }
    text[len] = '\0';
    drawText(p, x, y, text, scale, c);
}

void drawBlockSized(Picture &p, int px, int py, int size, Colour c)
{
    Colour dark = {(unsigned char)(c.r * 6 / 10), (unsigned char)(c.g * 6 / 10), (unsigned char)(c.b * 6 / 10)};
    Colour light = {(unsigned char)(c.r + (255 - c.r) / 2), (unsigned char)(c.g + (255 - c.g) / 2), (unsigned char)(c.b + (255 - c.b) / 2)};
    fillRect(p, px, py, size, size, dark);
    fillRect(p, px + 1, py + 1, size - 3, size - 3, light);
    fillRect(p, px + 3, py + 3, size - 6, size - 6, c);
}

void drawBox(Picture &p, int x, int y, int w, int h)
{
    fillRect(p, x - 3, y - 3, w + 6, h + 6, {90, 90, 110});
    fillRect(p, x, y, w, h, {10, 10, 18});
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

int hardDrop(const int board[ROWS][COLS], Piece &pc)
{
    int rows = 0;
    while (tryMove(board, pc, 0, 1))
    {
        rows++;
    }
    return rows;
}

Piece ghostOf(const int board[ROWS][COLS], const Piece &pc)
{
    Piece ghost = pc;
    hardDrop(board, ghost);
    return ghost;
}

void drawGhost(Picture &p, const Piece &ghost)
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
                    fillRect(p, px + 3, py + 3, CELL - 6, CELL - 6, {10, 10, 18});
                }
            }
            col++;
        }
        r++;
    }
}

bool pointInRect(int px, int py, int x, int y, int w, int h)
{
    return px >= x && px < x + w && py >= y && py < y + h;
}

void dimRegion(Picture &p, int x, int y, int w, int h)
{
    int row = y;
    while (row < y + h)
    {
        int col = x;
        while (col < x + w)
        {
            if (row >= 0 && row < p.H && col >= 0 && col < p.W)
            {
                p.pic[row][col][0] = p.pic[row][col][0] * 35 / 100;
                p.pic[row][col][1] = p.pic[row][col][1] * 35 / 100;
                p.pic[row][col][2] = p.pic[row][col][2] * 35 / 100;
            }
            col++;
        }
        row++;
    }
}

void drawCenteredText(Picture &p, int centerX, int y, const char *text, int scale, Colour c)
{
    drawText(p, centerX - textWidth(text, scale) / 2, y, text, scale, c);
}

void drawCenteredNumber(Picture &p, int centerX, int y, int value, int scale, Colour c)
{
    int digits = 1;
    int v = value;
    while (v >= 10)
    {
        v = v / 10;
        digits++;
    }
    int width = digits * 4 * scale - scale;
    drawNumber(p, centerX - width / 2, y, value, scale, c);
}

void drawButton(Picture &p, int x, int y, int w, int h, const char *label, bool hovered)
{
    Colour fill = {40, 40, 70};
    Colour border = {120, 120, 160};
    Colour text = {220, 220, 235};
    if (hovered)
    {
        fill = {80, 80, 130};
        border = {220, 220, 255};
        text = {255, 255, 255};
    }
    fillRect(p, x - 3, y - 3, w + 6, h + 6, border);
    fillRect(p, x, y, w, h, fill);
    drawCenteredText(p, x + w / 2, y + (h - 15) / 2, label, 3, text);
}