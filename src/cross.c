#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "../headers/point.h"
#include "../headers/cross.h"
#include "../headers/exit_codes.h"


// create routine for memory
Cross* cross_create(int x, int y, int colour)
{
    // handle invalid colour error
    if (colour < 1) return NULL;

    // create pointer
    Cross* cross = malloc(sizeof(Cross));

    // handle malloc error
    if (cross == NULL) return NULL;

    //assign data
    cross->x = x;
    cross->y = y;
    cross->colour = colour;

    // exit
    return cross;
}

// destroy routine for memory 
int cross_destroy(Cross* cross)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if(cross == NULL) return FAIL_NULL_POINTER;

    // destroy memory
    free(cross);

    // exit
    return SUCCESS;
}

// move to coordinate (x, y)
int cross_set(Cross* cross, int x, int y)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (cross == NULL) return FAIL_NULL_POINTER;

    // assign data 
    cross->x = x;
    cross->y = y;

    //exit
    return SUCCESS;
}

// move current coordinate by amount
int cross_move(Cross *cross, int x, int y)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (cross == NULL) return FAIL_NULL_POINTER;

    // assign data
    cross->x += x;
    cross->y += y;

    // exit
    return SUCCESS;
}

// set colour to be printed
int cross_set_colour(Cross* cross, int colour)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (cross == NULL) return FAIL_NULL_POINTER;

    // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    // assign data
    cross->colour = colour;

    // exit
    return SUCCESS;
}

// draw to ncurses screen
int cross_refresh(const Cross* cross)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (cross == NULL) return FAIL_NULL_POINTER;

    // get terminal dimensions
    int rows = 0;
    int cols = 0;

    getmaxyx(stdscr, rows, cols);

    // investigte this failure  
    // if (cols < 2) return FAIL;

    // calculate Cartesian boundaries
    int min_x = -(cols / 2) / 2;
    int max_x = (cols - 2 - cols / 2) / 2;

    int min_y = (rows / 2) - rows + 1;
    int max_y = rows / 2;

    // VERTICAL AXIS
    for (int y = min_y; y <= max_y; y++)
    {
        int value = abs(y - cross->y);
        point_int(cross->x, y, cross->colour, value);
    }

    // HORIZONTAL AXIS
    for (int x = min_x; x <= max_x; x++)
    {
        int value = abs(x - cross->x);

        if (value < 10)
        {
          point_int(x, cross->y, cross->colour, value);
        }
        else if (value < 100)
        {
            int tens = value / 10;
            int units = value % 10;

            point_int(x, cross->y, cross->colour, tens);

            if (cross->y > min_y)
            {
                // draw points
                int result = point_int(x, cross->y - 1, cross->colour, units);

                // handle draw error
                if(result != SUCCESS) return result;
            }
        }
    }

    return SUCCESS;
}

// create, refresh then destroy
int cross(int x, int y, int colour)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    // create pointer
    Cross* cross = cross_create(x, y, colour);

    // handle malloc error
    if (cross == NULL) return FAIL_CREATE;

    // draw to screen 
    int result = cross_refresh(cross);

    // free memory
    cross_destroy(cross);

    // exit
    return result;
}
