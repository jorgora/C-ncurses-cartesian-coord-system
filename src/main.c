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

    // create window pointer
    WINDOW* win = newwin(10, 20, 10, 10);

    // handle malloc error
    if(win == NULL) return EXIT_FAILURE;
    
    // refresh main screen to match whats in memory
    // equiv wrefresh(stdscr)
    refresh();

    // refresh window
    wrefresh(win);

    cross(0, 0); // centre cross

    const int MIN_X = -53;
    const int MAX_X = 53;

    for(int i = MIN_X; i < MAX_X; i++)
    {
        rect_outline(i, i, abs(i) % 25, sin(i) * 25, abs(i) % 25, "FX");
    }
    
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


