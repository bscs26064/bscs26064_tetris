// Roll number: bscs26064
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

const int K_RIGHT = 262;
const int K_LEFT = 263;
const int K_DOWN = 264;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int board[ROWS][COLS];

Piece cur;

int main()
{
    img.W = 520;
    img.H = 640;
    initPieces();
    cur = {3, 0, 3, 0};
    int c = 0;
    while (c < 9)
    {
        board[19][c] = 6;
        c++;
    }
    board[18][0] = 6;
    board[18][1] = 6;
    board[16][5] = 5;
    board[15][5] = 5;

    cout << "Q: quit\n";

    while (display(img, 60))
    {
        if (is_key_pressed('Q'))
        {
            close_display(); // display() returns false next time, so the loop ends
        }

        if (is_key_pressed(K_LEFT))
            tryMove(board, cur, -1, 0);
        if (is_key_pressed(K_RIGHT))
            tryMove(board, cur, 1, 0);
        if (is_key_pressed(K_DOWN))
            tryMove(board, cur, 0, 1);

        if (is_key_pressed('N'))
        {
            Piece test = cur;
            test.type++;
            if (test.type > 7)
                test.type = 1;
            if (!collides(board, test))
                cur = test;
        }
        if (is_key_pressed('R'))
        {
            Piece test = cur;
            test.rot = (test.rot + 1) % 4;
            if (!collides(board, test))
                cur = test;
        }

        fillRect(img, 0, 0, img.W, img.H, {20, 20, 30});
        drawBoard(img, board);
        drawPiece(img, cur);
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
