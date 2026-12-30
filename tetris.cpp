// Roll number: bscs26064
#include "picture.h"
#include "bonus.h"
#include "helper.h"
#include <iostream>
#include <string>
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
double fallInterval = 0.8;

int mode = MODE_CLASSIC;
int themeIndex = 0;
double records[MODE_COUNT] = {0, 0, 0, 0};
double playStart = 0;
double nextGarbage = 0;
double elapsed = 0;
bool finished = false;
bool newRecord = false;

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

void startGame(double now)
{
    resetGame();
    playStart = now;
    elapsed = 0;
    nextGarbage = now + garbageInterval(0);
    finished = false;
    newRecord = false;
    state = STATE_PLAYING;
}

void endGame(bool done)
{
    state = STATE_GAMEOVER;
    finished = done;
    double result = score;
    bool counts = true;
    if (mode == MODE_SPRINT)
    {
        result = elapsed;
        counts = done;
    }
    else if (mode == MODE_SURVIVAL)
    {
        result = elapsed;
    }
    newRecord = false;
    if (counts)
        newRecord = updateRecord(mode, result, records[mode]);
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

    cout << "Menu: Enter or click START, M mode, T theme   Play: Arrows move, Up/X rotate, Z rotate back, Space drop, C/Shift hold, P/Esc pause\n";

    while (display(img, 60))
    {
        double now = get_time();
        Position mouse = get_mouse_pos();
        bool click = is_mouse_left_pressed();
        Theme theme = getTheme(themeIndex);

        if (state == STATE_MENU)
        {
            bool overStart = pointInRect(mouse.x, mouse.y, 130, 285, 260, 44);
            bool overMode = pointInRect(mouse.x, mouse.y, 130, 350, 260, 44);
            bool overTheme = pointInRect(mouse.x, mouse.y, 130, 415, 260, 44);
            bool overQuit = pointInRect(mouse.x, mouse.y, 130, 480, 260, 44);
            if (is_key_pressed(K_ENTER) || (click && overStart))
                startGame(now);
            else if (is_key_pressed('M') || (click && overMode))
                mode = (mode + 1) % MODE_COUNT;
            else if (is_key_pressed('T') || (click && overTheme))
                themeIndex = (themeIndex + 1) % THEME_COUNT;
            else if (is_key_pressed('Q') || (click && overQuit))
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
                playStart = playStart + paused;
                nextGarbage = nextGarbage + paused;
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
                startGame(now);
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
            elapsed = now - playStart;
            if (modeIsFinished(mode, lines, elapsed))
            {
                endGame(true);
            }
            else if (mode == MODE_SURVIVAL && now >= nextGarbage && !clearing && !needSpawn)
            {
                nextGarbage = now + garbageInterval(elapsed);
                bool fits = addGarbageRow(board);
                while (collides(board, cur) && cur.y > -3)
                    cur.y--;
                lockStart = -1;
                if (!fits || collides(board, cur))
                    endGame(false);
            }
            else if (clearing)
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
                    endGame(false);
            }
            else
            {
                if ((is_key_pressed('C') || is_key_pressed(K_LSHIFT)) && holdPiece(cur, holdType, holdUsed, nextType, bag))
                {
                    nextFall = now + fallInterval;
                    lockStart = -1;
                    if (collides(board, cur))
                        endGame(false);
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

        fillRect(img, 0, 0, img.W, img.H, theme.bg);

        if (state == STATE_MENU)
        {
            drawCenteredText(img, 260, 90, "TETRIS", 10, theme.value);
            int i = 0;
            while (i < 7)
            {
                drawBlock(img, 125 + i * 40, 180, colourOf(i + 1));
                i++;
            }
            if (records[mode] > 0)
            {
                char text[16];
                drawCenteredText(img, 260, 232, "BEST", 3, theme.label);
                if (mode == MODE_SPRINT || mode == MODE_SURVIVAL)
                {
                    formatTime(records[mode], text);
                    drawCenteredText(img, 260, 252, text, 3, theme.value);
                }
                else
                {
                    drawCenteredNumber(img, 260, 252, (int)records[mode], 3, theme.value);
                }
            }
            string modeLabel = string("MODE: ") + modeName(mode);
            string themeLabel = string("THEME: ") + themeName(themeIndex);
            drawButton(img, 130, 285, 260, 44, "START", pointInRect(mouse.x, mouse.y, 130, 285, 260, 44), theme);
            drawButton(img, 130, 350, 260, 44, modeLabel.c_str(), pointInRect(mouse.x, mouse.y, 130, 350, 260, 44), theme);
            drawButton(img, 130, 415, 260, 44, themeLabel.c_str(), pointInRect(mouse.x, mouse.y, 130, 415, 260, 44), theme);
            drawButton(img, 130, 480, 260, 44, "QUIT", pointInRect(mouse.x, mouse.y, 130, 480, 260, 44), theme);
            drawCenteredText(img, 260, 545, "ARROWS MOVE  UP OR X ROTATE", 2, theme.hint);
            drawCenteredText(img, 260, 563, "Z ROTATE BACK  SPACE DROP", 2, theme.hint);
            drawCenteredText(img, 260, 581, "C OR SHIFT HOLD  P PAUSE", 2, theme.hint);
            drawCenteredText(img, 260, 599, "M MODE  T THEME  ENTER START", 2, theme.hint);
        }
        else
        {
            drawBoard(img, board, theme);
            if (clearing && ((int)((clearEnd - now) * 20)) % 2 == 0)
                drawFlashRows(img, fullRows, fullCount);
            if (!clearing && !needSpawn)
            {
                drawGhost(img, ghostOf(board, cur), theme);
                drawPiece(img, cur);
            }

            drawText(img, 350, 22, "NEXT", 3, theme.label);
            drawBox(img, 350, 44, 140, 80, theme);
            drawPreview(img, nextType, 350, 44, 140, 80);

            drawText(img, 350, 140, "HOLD", 3, theme.label);
            drawBox(img, 350, 162, 140, 80, theme);
            drawPreview(img, holdType, 350, 162, 140, 80);

            drawText(img, 350, 256, "SCORE", 3, theme.label);
            drawNumber(img, 350, 280, score, 4, theme.value);
            drawText(img, 350, 314, "LEVEL", 3, theme.label);
            drawNumber(img, 350, 338, level, 4, theme.value);
            drawText(img, 350, 372, "LINES", 3, theme.label);
            drawNumber(img, 350, 396, lines, 4, theme.value);

            char timeText[16];
            double shown = elapsed;
            if (mode == MODE_ULTRA)
            {
                shown = ULTRA_SECONDS - elapsed;
                if (shown < 0)
                    shown = 0;
                if (shown > (int)shown)
                    shown = (int)shown + 1;
                drawText(img, 350, 430, "TIME LEFT", 3, theme.label);
            }
            else
            {
                drawText(img, 350, 430, "TIME", 3, theme.label);
            }
            formatTime(shown, timeText);
            drawText(img, 350, 454, timeText, 4, theme.value);

            drawText(img, 350, 492, modeName(mode), 2, theme.value);
            drawText(img, 350, 510, modeGoal(mode), 2, theme.hint);

            drawText(img, 350, 536, "ARROWS MOVE", 2, theme.hint);
            drawText(img, 350, 554, "UP OR X ROTATE", 2, theme.hint);
            drawText(img, 350, 572, "Z ROTATE BACK", 2, theme.hint);
            drawText(img, 350, 590, "SPACE DROP", 2, theme.hint);
            drawText(img, 350, 608, "C OR SHIFT HOLD", 2, theme.hint);
            drawText(img, 350, 626, "P OR ESC PAUSE", 2, theme.hint);

            if (state == STATE_PAUSED)
            {
                dimRegion(img, BOARD_X, BOARD_Y, COLS * CELL, ROWS * CELL);
                drawCenteredText(img, 170, 230, "PAUSED", 5, theme.value);
                drawCenteredText(img, 170, 295, "P OR ESC RESUME", 2, theme.label);
                drawCenteredText(img, 170, 315, "M MENU", 2, theme.label);
                drawCenteredText(img, 170, 335, "Q QUIT", 2, theme.label);
            }
            else if (state == STATE_GAMEOVER)
            {
                dimRegion(img, BOARD_X, BOARD_Y, COLS * CELL, ROWS * CELL);
                const char *title = "GAME OVER";
                Colour titleColour = {255, 70, 70};
                if (finished)
                    titleColour = theme.value;
                if (finished && mode == MODE_SPRINT)
                    title = "COMPLETE";
                else if (finished && mode == MODE_ULTRA)
                    title = "TIME UP";
                drawCenteredText(img, 170, 170, title, 5, titleColour);

                char text[16];
                double shownTime = elapsed;
                if (mode == MODE_ULTRA && shownTime > ULTRA_SECONDS)
                    shownTime = ULTRA_SECONDS;
                drawCenteredText(img, 170, 228, "SCORE", 3, theme.label);
                drawCenteredNumber(img, 170, 252, score, 4, theme.value);
                drawCenteredText(img, 170, 292, "TIME", 3, theme.label);
                formatTime(shownTime, text);
                drawCenteredText(img, 170, 316, text, 4, theme.value);
                drawCenteredText(img, 170, 356, "BEST", 3, theme.label);
                if (records[mode] > 0)
                {
                    if (mode == MODE_SPRINT || mode == MODE_SURVIVAL)
                    {
                        formatTime(records[mode], text);
                        drawCenteredText(img, 170, 380, text, 4, theme.value);
                    }
                    else
                    {
                        drawCenteredNumber(img, 170, 380, (int)records[mode], 4, theme.value);
                    }
                }
                else
                {
                    drawCenteredText(img, 170, 380, "-", 4, theme.value);
                }
                if (newRecord)
                    drawCenteredText(img, 170, 414, "NEW RECORD", 3, {255, 220, 60});
                drawCenteredText(img, 170, 456, "ENTER PLAY AGAIN", 2, theme.label);
                drawCenteredText(img, 170, 476, "M MENU", 2, theme.label);
                drawCenteredText(img, 170, 496, "Q QUIT", 2, theme.label);
            }
        }
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp picture.cpp bonus.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp picture.cpp bonus.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp picture.cpp bonus.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
