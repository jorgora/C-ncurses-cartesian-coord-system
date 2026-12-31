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

#include "../headers/exit_codes.h"

// math functions
static double sin_function(double x)
{
 return sin(x/10) * 10; 
}

static double cos_function(double x)
{
 return cos(x/10) * 10; 
}

// initialise colours
static int init_colour(void)
{
    // handle no colour error
    if(!has_colors())
    {
        printw("Terminal does not support colours");
        getch();
        return FAIL_COLOUR_UNSUPPORTED;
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
    if(init_colour() == FAIL_COLOUR_UNSUPPORTED)
    {
        // end ncurses
        endwin();

        // exit
        return EXIT_FAILURE;
    }
  
    // background grid
    rect(-59, -32, 120, 70, 6, ".");

    // centre cross
    cross(0, 0, 6);

    // small rect
    rect(2, 10, 1, 1, 14, "()");

  // small rect
    rect(-10, 10, -5, -5, 15, "()");

    // math functions
    func(sin_function, 1, "GO");
    func(cos_function, 2, "PO");

    
    // refresh main screen to match memory. equivalent to  wrefresh(stdscr);
    refresh();

    // wait for keypress - returns int value of key
    getch();

    // end ncurses
    endwin();

    // exit
    return EXIT_SUCCESS;
}
