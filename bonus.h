// Roll number: bscs26064
#ifndef BONUS_H
#define BONUS_H

#include "picture.h"

const int MODE_CLASSIC = 0;
const int MODE_SPRINT = 1;
const int MODE_ULTRA = 2;
const int MODE_SURVIVAL = 3;
const int MODE_COUNT = 4;

const int SPRINT_LINES = 40;
const double ULTRA_SECONDS = 120.0;

const int THEME_COUNT = 4;

Theme getTheme(int index);

const char *themeName(int index);

const char *modeName(int mode);

const char *modeGoal(int mode);

bool modeIsFinished(int mode, int lines, double elapsed);

double garbageInterval(double elapsed);

bool addGarbageRow(int board[ROWS][COLS]);

bool updateRecord(int mode, double value, double &record);

void formatTime(double seconds, char *text);

Piece ghostOf(const int board[ROWS][COLS], const Piece &pc);

void drawGhost(Picture &p, const Piece &ghost, const Theme &t);

void drawPreview(Picture &p, int type, int x, int y, int w, int h);

bool holdPiece(Piece &cur, int &holdType, bool &holdUsed, int &nextType, Bag &bag);

#endif