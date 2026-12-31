#ifndef RECT_OUTLINE_H_
#define RECT_OUTLINE_H_

#include "exit_codes.h"

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    int colour;
    char* str; 
} Rect_Outline;

// create routine for memory
Rect_Outline* rect_outline_create(int x, int y, int width, int height, int colour, const char* str);

// destroy routine for memory
Exit_Code rect_outline_destroy(Rect_Outline* rect_outline);

// set colour to be printed
Exit_Code rect_outline_set_colour(Rect_Outline* rect, int colour);

// set string to be printed
Exit_Code rect_outline_set_str(Rect_Outline* rect, const char* str);

// draw to ncurses screen
Exit_Code rect_outline_refresh(const Rect_Outline* rect);

// create, refresh then destroy (drawn to screen)
Exit_Code rect_outline(int x, int y, int width, int height, int colour, const char* str);

#endif // RECT_OUTLINE_H_
