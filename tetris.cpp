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
const int K_ESC = 256;
const int K_SPACE = 32;
const int K_LSHIFT = 340;

const int STATE_MENU = 0;
const int STATE_PLAYING = 1;
const int STATE_PAUSED = 2;
const int STATE_GAMEOVER = 3;

Picture img; // Draw everything into this Picture and display() will show it in a window.

int board[ROWS][COLS];

Piece cur;
Bag bag;
int nextType;
int holdType = 0;
bool holdUsed = false;
int state = STATE_MENU;
bool needSpawn = true;
bool clearing = false;
int fullRows[4];
int fullCount = 0;
int score = 0;
int lines = 0;
int level = 1;
int bestScore = 0;
double fallInterval = 0.8;

void resetGame()
{
    clearBoard(board);
    score = 0;
    lines = 0;
    level = 1;
    fallInterval = fallIntervalFor(level);
    resetBag(bag);
    nextType = takeFromBag(bag);
    holdType = 0;
    holdUsed = false;
    needSpawn = true;
    clearing = false;
}

void endGame()
{
    state = STATE_GAMEOVER;
    if (score > bestScore)
        bestScore = score;
}

int main()
{
    img.W = 520;
    img.H = 640;
    srand((unsigned)time(0));
    initPieces();
    resetGame();

    double nextFall = get_time() + fallInterval;
    double nextLeft = 0;
    double nextRight = 0;
    double nextDown = 0;
    double lockDelay = 0.5;
    double lockStart = -1;
    double clearDelay = 0.3;
    double clearEnd = 0;
    double pauseStart = 0;

    cout << "Menu: Enter or click START   Play: Arrows move, Up/X rotate, Z rotate back, Space drop, C/Shift hold, P/Esc pause\n";

    while (display(img, 60))
    {
        double now = get_time();
        Position mouse = get_mouse_pos();
        bool click = is_mouse_left_pressed();

        if (state == STATE_MENU)
        {
            bool overStart = pointInRect(mouse.x, mouse.y, 170, 300, 180, 50);
            bool overQuit = pointInRect(mouse.x, mouse.y, 170, 370, 180, 50);
            if (is_key_pressed(K_ENTER) || (click && overStart))
            {
                resetGame();
                state = STATE_PLAYING;
            }
            if (is_key_pressed('Q') || (click && overQuit))
            {
                close_display(); // display() returns false next time, so the loop ends
            }
        }
        else if (state == STATE_PAUSED)
        {
            if (is_key_pressed('P') || is_key_pressed(K_ESC))
            {
                double paused = now - pauseStart;
                nextFall = nextFall + paused;
                clearEnd = clearEnd + paused;
                if (lockStart >= 0)
                    lockStart = lockStart + paused;
                state = STATE_PLAYING;
            }
            if (is_key_pressed('M'))
                state = STATE_MENU;
            if (is_key_pressed('Q'))
                close_display();
        }
        else if (state == STATE_GAMEOVER)
        {
            if (is_key_pressed(K_ENTER))
            {
                resetGame();
                state = STATE_PLAYING;
            }
            if (is_key_pressed('M'))
                state = STATE_MENU;
            if (is_key_pressed('Q'))
                close_display();
        }
        else if (is_key_pressed('P') || is_key_pressed(K_ESC))
        {
            pauseStart = now;
            state = STATE_PAUSED;
        }
        else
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
                    endGame();
            }
            else
            {
                if ((is_key_pressed('C') || is_key_pressed(K_LSHIFT)) && !holdUsed)
                {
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
                    nextFall = now + fallInterval;
                    lockStart = -1;
                    if (collides(board, cur))
                        endGame();
                }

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

                bool dropNow = false;
                if (is_key_pressed(K_SPACE))
                {
                    score = score + 2 * hardDrop(board, cur);
                    dropNow = true;
                }

                if (state == STATE_PLAYING && isGrounded(board, cur))
                {
                    if (lockStart < 0)
                        lockStart = now;
                    if (dropNow || now - lockStart >= lockDelay)
                    {
                        lockPiece(board, cur);
                        lockStart = -1;
                        needSpawn = true;
                        holdUsed = false;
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

        fillRect(img, 0, 0, img.W, img.H, {20, 20, 30});

        if (state == STATE_MENU)
        {
            drawCenteredText(img, 260, 90, "TETRIS", 10, {255, 255, 255});
            int i = 0;
            while (i < 7)
            {
                drawBlock(img, 125 + i * 40, 180, colourOf(i + 1));
                i++;
            }
            if (bestScore > 0)
            {
                drawCenteredText(img, 260, 240, "BEST", 3, {200, 200, 220});
                drawCenteredNumber(img, 260, 262, bestScore, 3, {255, 255, 255});
            }
            drawButton(img, 170, 300, 180, 50, "START", pointInRect(mouse.x, mouse.y, 170, 300, 180, 50));
            drawButton(img, 170, 370, 180, 50, "QUIT", pointInRect(mouse.x, mouse.y, 170, 370, 180, 50));
            drawCenteredText(img, 260, 450, "ARROWS MOVE", 2, {140, 140, 160});
            drawCenteredText(img, 260, 468, "UP OR X ROTATE", 2, {140, 140, 160});
            drawCenteredText(img, 260, 486, "Z ROTATE BACK", 2, {140, 140, 160});
            drawCenteredText(img, 260, 504, "SPACE HARD DROP", 2, {140, 140, 160});
            drawCenteredText(img, 260, 522, "C OR SHIFT HOLD", 2, {140, 140, 160});
            drawCenteredText(img, 260, 540, "P OR ESC PAUSE", 2, {140, 140, 160});
            drawCenteredText(img, 260, 558, "ENTER START", 2, {140, 140, 160});
        }
        else
        {
            drawBoard(img, board);
            if (clearing && ((int)((clearEnd - now) * 20)) % 2 == 0)
                drawFlashRows(img, fullRows, fullCount);
            if (!clearing && !needSpawn)
            {
                drawGhost(img, ghostOf(board, cur));
                drawPiece(img, cur);
            }

            drawText(img, 350, 22, "NEXT", 3, {200, 200, 220});
            drawBox(img, 350, 44, 140, 80);
            drawPreview(img, nextType, 350, 44, 140, 80);

            drawText(img, 350, 140, "HOLD", 3, {200, 200, 220});
            drawBox(img, 350, 162, 140, 80);
            drawPreview(img, holdType, 350, 162, 140, 80);

            drawText(img, 350, 262, "SCORE", 3, {200, 200, 220});
            drawNumber(img, 350, 288, score, 4, {255, 255, 255});
            drawText(img, 350, 328, "LEVEL", 3, {200, 200, 220});
            drawNumber(img, 350, 354, level, 4, {255, 255, 255});
            drawText(img, 350, 394, "LINES", 3, {200, 200, 220});
            drawNumber(img, 350, 420, lines, 4, {255, 255, 255});

            drawText(img, 350, 470, "ARROWS MOVE", 2, {140, 140, 160});
            drawText(img, 350, 488, "UP OR X ROTATE", 2, {140, 140, 160});
            drawText(img, 350, 506, "Z ROTATE BACK", 2, {140, 140, 160});
            drawText(img, 350, 524, "SPACE DROP", 2, {140, 140, 160});
            drawText(img, 350, 542, "C OR SHIFT HOLD", 2, {140, 140, 160});
            drawText(img, 350, 560, "P OR ESC PAUSE", 2, {140, 140, 160});

            if (state == STATE_PAUSED)
            {
                dimRegion(img, BOARD_X, BOARD_Y, COLS * CELL, ROWS * CELL);
                drawCenteredText(img, 170, 230, "PAUSED", 5, {255, 255, 255});
                drawCenteredText(img, 170, 295, "P OR ESC RESUME", 2, {200, 200, 220});
                drawCenteredText(img, 170, 315, "M MENU", 2, {200, 200, 220});
                drawCenteredText(img, 170, 335, "Q QUIT", 2, {200, 200, 220});
            }
            else if (state == STATE_GAMEOVER)
            {
                dimRegion(img, BOARD_X, BOARD_Y, COLS * CELL, ROWS * CELL);
                drawCenteredText(img, 170, 190, "GAME OVER", 5, {255, 70, 70});
                drawCenteredText(img, 170, 262, "SCORE", 3, {200, 200, 220});
                drawCenteredNumber(img, 170, 287, score, 4, {255, 255, 255});
                drawCenteredText(img, 170, 327, "BEST", 3, {200, 200, 220});
                drawCenteredNumber(img, 170, 352, bestScore, 4, {255, 255, 255});
                drawCenteredText(img, 170, 412, "ENTER PLAY AGAIN", 2, {200, 200, 220});
                drawCenteredText(img, 170, 432, "M MENU", 2, {200, 200, 220});
                drawCenteredText(img, 170, 452, "Q QUIT", 2, {200, 200, 220});
            }
        }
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
