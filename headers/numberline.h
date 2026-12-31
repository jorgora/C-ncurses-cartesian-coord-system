#ifndef NUMBERLINE_H_
#define NUMBERLINE_H_

#include "exit_codes.h"

typedef struct
{
    int x;
    int y;
    int length;
    int colour;
} Numberline;

// create routine for memory
Numberline* numberline_create(int x, int y, int length, int colour);

// destroy routine for memory
Exit_Code numberline_destroy(Numberline* numberline);

// draw to ncurses screen
Exit_Code numberline_refresh(const Numberline* numberline);

// create, refresh then destroy, drawn on screen
Exit_Code numberline(int x, int y, int length, int colour);

#endif // NUMBERLINE_H_
