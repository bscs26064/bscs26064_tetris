// Roll number: bscs26064
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int K_RIGHT = 262;
const int K_LEFT = 263;
const int K_DOWN = 264;
const int K_UP = 265;
const int K_ENTER = 257;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int board[ROWS][COLS];

Piece cur;
Bag bag;
int nextType;
bool gameOver = false;
bool needSpawn = true;
bool clearing = false;
int fullRows[4];
int fullCount = 0;
int score = 0;
int lines = 0;
int level = 1;

int main()
{
    img.W = 520;
    img.H = 640;
    srand((unsigned)time(0));
    initPieces();

    resetBag(bag);
    nextType = takeFromBag(bag);

    double fallInterval = fallIntervalFor(level);
    double nextFall = get_time() + fallInterval;
    double nextLeft = 0;
    double nextRight = 0;
    double nextDown = 0;
    double lockDelay = 0.5;
    double lockStart = -1;
    double clearDelay = 0.3;
    double clearEnd = 0;

    cout << "Q: quit   Arrows: move (hold to repeat)   Up/X: rotate   Z: rotate back   Enter: restart after game over\n";

    while (display(img, 60))
    {
        if (is_key_pressed('Q'))
        {
            close_display(); // display() returns false next time, so the loop ends
        }

        double now = get_time();

        if (!gameOver)
        {
            if (clearing)
            {
                if (now >= clearEnd)
                {
                    int removed = clearFullRows(board);
                    lines = lines + removed;
                    score = score + lineScore(removed, level);
                    level = levelFor(lines);
                    fallInterval = fallIntervalFor(level);
                    clearing = false;
                    cout << "Score: " << score << "   Lines: " << lines << "   Level: " << level << "\n";
                }
            }
            else if (needSpawn)
            {
                cur = spawnPiece(nextType);
                nextType = takeFromBag(bag);
                nextFall = now + fallInterval;
                lockStart = -1;
                needSpawn = false;
                if (collides(board, cur))
                {
                    gameOver = true;
                    cout << "GAME OVER - press Enter to play again\n";
                }
            }
            else
            {
                if (keyRepeat(is_key_down(K_LEFT), is_key_pressed(K_LEFT), now, nextLeft, 0.17, 0.05))
                    tryMove(board, cur, -1, 0);
                if (keyRepeat(is_key_down(K_RIGHT), is_key_pressed(K_RIGHT), now, nextRight, 0.17, 0.05))
                    tryMove(board, cur, 1, 0);
                if (keyRepeat(is_key_down(K_DOWN), is_key_pressed(K_DOWN), now, nextDown, 0.05, 0.05))
                {
                    if (tryMove(board, cur, 0, 1))
                        score = score + 1;
                }
                if (timeUp(now, nextFall, fallInterval))
                    tryMove(board, cur, 0, 1);

                if (is_key_pressed(K_UP) || is_key_pressed('X'))
                    tryRotate(board, cur, 1);
                if (is_key_pressed('Z'))
                    tryRotate(board, cur, -1);

                if (isGrounded(board, cur))
                {
                    if (lockStart < 0)
                        lockStart = now;
                    if (now - lockStart >= lockDelay)
                    {
                        lockPiece(board, cur);
                        lockStart = -1;
                        needSpawn = true;
                        fullCount = findFullRows(board, fullRows);
                        if (fullCount > 0)
                        {
                            clearing = true;
                            clearEnd = now + clearDelay;
                        }
                    }
                }
                else
                {
                    lockStart = -1;
                }
            }
        }
        else
        {
            if (is_key_pressed(K_ENTER))
            {
                clearBoard(board);
                score = 0;
                lines = 0;
                level = 1;
                fallInterval = fallIntervalFor(level);
                resetBag(bag);
                nextType = takeFromBag(bag);
                needSpawn = true;
                clearing = false;
                gameOver = false;
            }
        }

        fillRect(img, 0, 0, img.W, img.H, {20, 20, 30});
        drawBoard(img, board);
        if (clearing && ((int)((clearEnd - now) * 20)) % 2 == 0)
            drawFlashRows(img, fullRows, fullCount);
        if (!clearing && !needSpawn)
            drawPiece(img, cur);

        drawText(img, 350, 30, "NEXT", 3, {200, 200, 220});
        drawBox(img, 350, 55, 140, 100);
        drawPreview(img, nextType, 350, 55, 140, 100);

        drawText(img, 350, 185, "SCORE", 3, {200, 200, 220});
        drawNumber(img, 350, 215, score, 4, {255, 255, 255});
        drawText(img, 350, 275, "LEVEL", 3, {200, 200, 220});
        drawNumber(img, 350, 305, level, 4, {255, 255, 255});
        drawText(img, 350, 365, "LINES", 3, {200, 200, 220});
        drawNumber(img, 350, 395, lines, 4, {255, 255, 255});

        drawText(img, 350, 470, "ARROWS MOVE", 2, {140, 140, 160});
        drawText(img, 350, 490, "UP OR X ROTATE", 2, {140, 140, 160});
        drawText(img, 350, 510, "Z ROTATE BACK", 2, {140, 140, 160});
        drawText(img, 350, 530, "ENTER RESTART", 2, {140, 140, 160});
        drawText(img, 350, 550, "Q QUIT", 2, {140, 140, 160});
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp picture.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
