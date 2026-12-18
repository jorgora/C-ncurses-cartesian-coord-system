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

    
    cross(0, 0); // centre cross

/*
    const int MIN_X = -53;
    const int MAX_X = 53;

    // weird rect_outline glitch
    for(int i = MIN_X; i < MAX_X; i++)
    {
        if(i % 2 == 0)
        {
            rect_outline(i, i, abs(i) % 25, sin(i) * 25, abs(i) % 25, "FX");
        }
        else
        {
            rect_outline(i, i, abs(i) % 25, sin(i) * 25, abs(i) % 25, "EP");
        }
    }
*/

    func(sin_function, 1, "GO");
    func(cos_function, 2, "PO");

    
    // refresh main screen to match memory. equivalent to  wrefresh(stdscr);
    refresh();

    // wait for keypress - returns int value of key
    getch();

    // end ncurses
    endwin();

    // exit program
    return EXIT_SUCCESS;
}


