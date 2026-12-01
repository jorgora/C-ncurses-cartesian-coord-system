#include <math.h>
#include <stdlib.h>
#include <ncurses.h>

#include "../headers/point.h"
#include "../headers/circle.h"
#include "../headers/circle_outline.h"
#include "../headers/rect.h"
#include "../headers/rect_outline.h"
#include "../headers/cross.h"
#include "../headers/colour_pairs.h"
#include "../headers/func.h"
#include "../headers/numberline.h"

#define SUCCESS 0
#define FAIL -1


double sin_function(double x)
{
 return sin(x/10) * 10; 
}

double cos_function(double x)
{
 return cos(x/10) * 10; 
}

void draw_functions(void)
{
    func(sin_function, 1, "GO");
    func(cos_function, 2, "PO");
}

void draw_face(void)
{
    // face background
    rect(-40, 1, 26, 20, 20, "GW");

    // mouth
    rect(-38, 3, 22, 2, 5, "5%");

    // mouth line
    for(int i = -38; i < - 15; i ++)
    {
        point(i, 4, 0, "64");
    }

    // left eye
    rect(-38, 10, 8, 8, 27, " #");
    rect(-37, 11, 6, 6, 26, "B0");
    point(-32, 16, 27, " #");

    // right eye
    rect(-24, 10, 8, 8, 27, " #");
    rect(-23, 11, 6, 6, 26, "B0");
    point(-18, 16, 27, " #");

    // nose line
    for(int i = 7; i < 19; i++)
    {
        point(-27, i, 26, "B0");
    }

    // nose body
    for(int i = -29; i < -24; i++)
    {
        point(i, 7, 22, "NS");
        point(i, 8, 22, "NS");
    }

    // hair
    for(int i = -40; i < -13; i++)
    {
        point(i, 22, 15, "NS");
        point(i, 23, 15, "NS");
    }
}

// initialise colours
int init_colour(void)
{
    // handle no colour error
    if(!has_colors())
    {
        printw("Terminal does not support colours");
        getch();
        return FAIL;
    }

    // start ncurses colors
    start_color();

    // make a lot of colour pairs
    colour_pairs_init();

    // exit
   return SUCCESS; 
}


int main(void)
{
    // start ncurses
    initscr();

    // init colour or handle no colour error
    if(init_colour() == FAIL) return EXIT_FAILURE;

    // create window pointer
    WINDOW* win = newwin(10, 20, 10, 10);

    // handle malloc error
    if(win == NULL) return EXIT_FAILURE;
    
    // refresh main screen to match whats in memory
    // equiv wrefresh(stdscr)
    refresh();

    // refresh window
    wrefresh(win);

    // dot grid
    // rect(-70, -70, 150, 150, 6, ". "); // old green
    rect(-60, 0, 120, 30 , 10, " ."); // yellow starry night

    // variables for scanning whole x axis
    const int X_AXIS_START  = -53;
    const int X_AXIS_END = 53;
    
    // for each x axis pixel
    for(int i = X_AXIS_START; i < X_AXIS_END; i+=2)
    {
        // draw a blank
        rect(i, 0, 0, 30 , 10, "  ");
    }

    // circle
    circle(0, 0, 12, 10, "W1"); // sun
    circle(38,  14, 8, 18, "xz"); // moon
    
    // numbered cross
    cross(0, 0);

    // draw face
    draw_face();

    // small rect
    rect(7, -7, 1, 0, 7, "PY");

    // functions
    draw_functions();

    // numberline
    numberline(4, 14, 15, 5);
    
    // rects
    rect(-15, 10, 5, 5, 03, "DE");
    rect_outline(-15, -15, 10, 10, 14, "FX");

    // refresh window
    wrefresh(win);

    // refresh main screen to match whats in memory
    // equiv wrefresh(stdscr)
    refresh();

    // wait for keypress - returns int value of key
    getch();

    // end ncurses
    endwin();

    //free memory
    free(win);

    // exit program
    return EXIT_SUCCESS;
}


