#ifndef NUMBERLINE_H_
#define NUMBERLINE_H_

typedef struct
{
    int x;
    int y;
    int length;
    int colour;
} Numberline;

//create routine in memory
Numberline* numberline_create(int x, int y, int length, int colour);

//draw to ncurses screen
int numberline_refresh(const Numberline* numberline);

// create, refresh then destroy, drawn on screen
int numberline(int x, int y, int length, int colour);

#endif // NUMBERLINE_H_
