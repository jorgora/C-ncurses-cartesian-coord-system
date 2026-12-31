#include <ncurses.h>
#include <stdlib.h>

#include "../headers/numberline.h"
#include "../headers/point.h"
#include "../headers/exit_codes.h"

//create routine in memory
Numberline* numberline_create(int x, int y, int length, int colour)
{
    // handle invalid colour error
    if (colour < 1) return NULL;

    // create pointer
    Numberline* numberline = malloc(sizeof(Numberline));

    // handle malloc error
    if (numberline == NULL) return NULL;

    // assign data
    numberline->x = x;
    numberline->y = y;
    numberline->length = length;
    numberline->colour= colour;

    // exit
    return numberline;
}

// destroy routine for memory 
int numberline_destroy(Numberline* numberline)
{
    // handle NULL pointer error
    if(numberline == NULL) return FAIL_NULL_PASSED;

    // destroy memory
    free(numberline);

    // exit
    return SUCCESS;
}

//draw to ncurses screen
int numberline_refresh(const Numberline* numberline)
{
    // handle NULL pointer error
    if(numberline == NULL) return FAIL_NULL_PASSED;

    // turn on colour
    attron(COLOR_PAIR(numberline->colour));
    
    for(int i = numberline->x; i < (numberline->x + numberline->length + 1); i++)
    {
        int result = point(numberline->x + i, numberline->y, numberline->colour, "0-");
      
        if(result == FAIL_DRAW) return FAIL_DRAW;

    }

    // turn off colour
    attroff(COLOR_PAIR(numberline->colour));

    // exit
    return SUCCESS;
}

// create, refresh then destroy, drawn on screen
int numberline(int x, int y, int length, int colour)
{
    // handle invalid colour error
     if (colour < 1) return FAIL_INVALID_COLOUR;
  
    // create pointer
    Numberline *numberline = numberline_create(x, y, length, colour);

    // handle malloc error
    if (numberline == NULL) return FAIL_NULL_CREATE;
 
    // draw to screen
    int result = numberline_refresh(numberline);

    // free memory
    numberline_destroy(numberline);

    // handle refresh fail
    if (result == FAIL_DRAW) return FAIL_DRAW;
 
    // exit
    return SUCCESS;
}





