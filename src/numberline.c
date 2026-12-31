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
Exit_Code numberline_destroy(Numberline* numberline)
{
    // handle NULL pointer error
    if(numberline == NULL) return FAIL_NULL_POINTER;

    // destroy memory
    free(numberline);

    // exit
    return SUCCESS;
}

//draw to ncurses screen
Exit_Code numberline_refresh(const Numberline* numberline)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if(numberline == NULL) return FAIL_NULL_POINTER;
    
    for(int i = numberline->x; i < (numberline->x + numberline->length + 1); i++)
    {
        // draw points
        Exit_Code exit_code = point(numberline->x + i, numberline->y, numberline->colour, "0-");

        // handle draw error
        if(exit_code != SUCCESS) return exit_code;

    }
 
    // exit
    return SUCCESS;
}

// create, refresh then destroy, drawn on screen
Exit_Code numberline(int x, int y, int length, int colour)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;
  
    // create pointer
    Numberline *numberline = numberline_create(x, y, length, colour);

    // handle malloc error
    if (numberline == NULL) return FAIL_CREATE;
 
    // draw to screen
    Exit_Code exit_code = numberline_refresh(numberline);

    // free memory
    numberline_destroy(numberline);
  
    // exit
    return exit_code;
}





