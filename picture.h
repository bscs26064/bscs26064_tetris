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

void fillRect(Picture &p, int x, int y, int w, int h, Colour c);

const int COLS = 10;
const int ROWS = 20;
const int CELL = 30;
const int BOARD_X = 20;
const int BOARD_Y = 20;

Colour colourOf(int id);

void drawBlock(Picture &p, int px, int py, Colour c);

void drawBoard(Picture &p, const int board[ROWS][COLS]);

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

#endif // PICTURE_H
