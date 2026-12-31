#ifndef CIRCLE_H_
#define CIRCLE_H_

#include "exit_codes.h"

typedef struct
{
    int x;
    int y;
    int radius;
    int colour;
    char* str; 
} Circle;

// create routine for memory
Circle* circle_create(int x, int y, int radius, int colour, const char* str);

// destroy routine for memory
Exit_Code circle_destroy(Circle* circle);

//draw to ncurses screen
Exit_Code circle_refresh(const Circle* circle);

//create, refresh then destroy (draw to screen)
Exit_Code circle(int x, int y, int radius, int colour, const char* str);

#endif // CIRCLE_H_
