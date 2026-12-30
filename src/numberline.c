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
static void numberline_destroy(Numberline* numberline)
{
    // do nothing if already NULL
    if(numberline== NULL) return;

    // destroy memory
    free(numberline);
}

//draw to ncurses screen
int numberline_refresh(const Numberline* numberline)
{
    //int counter = 0;
    
    for(int i = numberline->x; i < (numberline->x + numberline->length + 1); i++)
    {
        point(numberline->x + i, numberline->y, numberline->colour, "0-");
        //counter++;
    }
}

// create, refresh then destroy, drawn on screen
int numberline(int x, int y, int length, int colour)
{
    // handle invalid colour error
     if (colour < 1) return FAIL;
  
    // create pointer
    Numberline *numberline = numberline_create(x, y, length, colour);

    // handle malloc error
    if (numberline == NULL) return FAIL;
 
    // draw to screen
    int result = numberline_refresh(numberline);

    // free memory
    numberline_destroy(numberline);

    // handle refresh fail
    if (result == FAIL) return FAIL;
 
    // exit
    return SUCCESS;
}





