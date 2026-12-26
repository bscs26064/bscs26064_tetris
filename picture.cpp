// Roll number: bscs26064
#include "picture.h"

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