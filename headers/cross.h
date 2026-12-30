#ifndef CROSS_H_
#define CROSS_H_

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
int cross_destroy(Cross* cross);

// move current coordinate by amount
int cross_move(Cross* cross, int x, int y);

// move to coordinate (x, y)
int cross_set(Cross* cross, int x, int y);

// draw to ncurses screen
int cross_refresh(const Cross* cross);

// set colour to be printed
int cross_set_colour(Cross* cross, int colour);

// create, refresh, then destory (drawn on the screen)
int cross(int x, int y, int colour);

#endif
