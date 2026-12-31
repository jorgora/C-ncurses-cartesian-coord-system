#ifndef CROSS_H_
#define CROSS_H_

#include "exit_codes.h"

// struct definition
typedef struct
{
    int x;
    int y;
    int colour;
} Cross;

// create routine for memory
Cross* cross_create(int x, int y, int colour);

// destroy routine for memory
Exit_Code cross_destroy(Cross* cross);

// move current coordinate by amount
Exit_Code cross_move(Cross* cross, int x, int y);

// move to coordinate (x, y)
Exit_Code cross_set(Cross* cross, int x, int y);

// draw to ncurses screen
Exit_Code cross_refresh(const Cross* cross);

// set colour to be printed
Exit_Code cross_set_colour(Cross* cross, int colour);

// create, refresh, then destory (drawn on the screen)
Exit_Code cross(int x, int y, int colour);

#endif
