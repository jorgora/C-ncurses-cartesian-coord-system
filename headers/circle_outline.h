#ifndef CIRCLE_OUTLINE_H_
#define CIRCLE_OUTLINE_H_

typedef struct
{
    int x;
    int y;
    int radius;
    int colour;
    char* str; 
} Circle_Outline;

// create routine for memory
Circle_Outline* circle_outline_create(int x, int y, int radius, int colour, const char* str);

// destroy routine for memory
int circle_outline_destroy(Circle_Outline* circle_outline);

//draw to ncurses screen
int circle_outline_refresh(const Circle_Outline* circle);

//create, refresh then destroy (draw to screen)
int circle_outline(int x, int y, int radius, int colour, const char* str);

#endif // CIRCLE_OUTLINE_H_
