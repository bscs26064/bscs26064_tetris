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

inline void fillRect(Picture &p, int x, int y, int w, int h, Colour c)
{
    for (int row = y; row < y + h; row++)
    {
        for (int col = x; col < x + w; col++)
        {
            if (row < 0 || row >= p.H || col < 0 || col >= p.W)
                continue;
            p.pic[row][col][0] = c.r;
            p.pic[row][col][1] = c.g;
            p.pic[row][col][2] = c.b;
        }
    }
}
#endif // PICTURE_H
