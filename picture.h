// Roll number: bscs26064
#ifndef PICTURE_H
#define PICTURE_H

struct Picture
{
    unsigned char pic[1000][1000][3]; // [row y][column x][colour: 0 = red, 1 = green, 2 = blue]
    int W;                            // width of the picture in use
    int H;                            // height of the picture in use
};

/*

display() in helper.h shows a Picture in the window. Everything you want on the
screen (the board, the falling pieces, the score, ...) must be drawn into a
Picture by your own code.

You may change and extend this file. You design the rest of the game yourself.

*/

struct Colour
{
    unsigned char r, g, b;
};

struct Theme
{
    Colour bg;
    Colour boardBg;
    Colour grid;
    Colour frame;
    Colour label;
    Colour value;
    Colour hint;
};

void fillRect(Picture &p, int x, int y, int w, int h, Colour c);

const int COLS = 10;
const int ROWS = 20;
const int CELL = 30;
const int BOARD_X = 20;
const int BOARD_Y = 20;

Colour colourOf(int id);

void drawBlock(Picture &p, int px, int py, Colour c);

void drawBoard(Picture &p, const int board[ROWS][COLS], const Theme &t);

struct Piece
{
    int type;
    int rot;
    int x;
    int y;
};

void initPieces();

int pieceCell(int type, int rot, int r, int c);

void drawPiece(Picture &p, const Piece &pc);

bool collides(const int board[ROWS][COLS], const Piece &pc);

bool tryMove(const int board[ROWS][COLS], Piece &pc, int dx, int dy);

bool timeUp(double now, double &nextTime, double interval);

bool keyRepeat(bool down, bool pressed, double now, double &nextTime, double firstDelay, double interval);

struct Bag
{
    int items[7];
    int pos;
};

void resetBag(Bag &bag);

int takeFromBag(Bag &bag);

Piece spawnPiece(int type);

bool isGrounded(const int board[ROWS][COLS], const Piece &pc);

void lockPiece(int board[ROWS][COLS], const Piece &pc);

void clearBoard(int board[ROWS][COLS]);

bool tryRotate(const int board[ROWS][COLS], Piece &pc, int direction);

int findFullRows(const int board[ROWS][COLS], int rows[4]);

int clearFullRows(int board[ROWS][COLS]);

void drawFlashRows(Picture &p, const int rows[4], int count);

int lineScore(int linesCleared, int level);

int levelFor(int totalLines);

double fallIntervalFor(int level);

void drawText(Picture &p, int x, int y, const char *text, int scale, Colour c);

void drawNumber(Picture &p, int x, int y, int value, int scale, Colour c);

int textWidth(const char *text, int scale);

void drawBlockSized(Picture &p, int px, int py, int size, Colour c);

void drawBox(Picture &p, int x, int y, int w, int h, const Theme &t);

int hardDrop(const int board[ROWS][COLS], Piece &pc);

bool pointInRect(int px, int py, int x, int y, int w, int h);

void dimRegion(Picture &p, int x, int y, int w, int h);

void drawCenteredText(Picture &p, int centerX, int y, const char *text, int scale, Colour c);

void drawCenteredNumber(Picture &p, int centerX, int y, int value, int scale, Colour c);

void drawButton(Picture &p, int x, int y, int w, int h, const char *label, bool hovered, const Theme &t);

#endif // PICTURE_H
