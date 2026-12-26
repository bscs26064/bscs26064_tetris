// Roll number: bscs26064
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int board[ROWS][COLS];

int main()
{
    img.W = 520;
    img.H = 640;

    cout << "Q: quit\n";

    while (display(img, 60))
    {
        if (is_key_pressed('Q'))
        {
            close_display(); // display() returns false next time, so the loop ends
        }
        // Your game goes here.
        int c = 0;
        while (c < COLS)
        {
            board[19][c] = (c % 7) + 1;
            c++;
        }
        c = 0;
        while (c < 8)
        {
            board[18][c] = 3;
            c++;
        }
        board[17][2] = 1;
        board[17][3] = 2;
        board[17][4] = 5;

        while (display(img, 60))
        {
            if (is_key_pressed('Q'))
            {
                close_display();
            }
            fillRect(img, 0, 0, img.W, img.H, {20, 20, 30});
            drawBoard(img, board);
        }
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
