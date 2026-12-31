#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "../headers/point.h"
#include "../headers/rect_outline.h"
#include "../headers/exit_codes.h"

// create routine for memory
Rect_Outline *rect_outline_create(int x, int y, int width, int height, int colour, const char *str)
{
   // handle invalid colour error
    if (colour < 1) return NULL;

    // handle NULL str error
    if (str == NULL) return NULL;

    // create pointer
    Rect_Outline *rect_outline = malloc(sizeof(Rect_Outline));

    // handle malloc error
    if (rect_outline == NULL) return NULL;

    // create new string
    char* new_str = strdup(str);

    // handle string allocation error
    if (new_str == NULL)
    {
        free(rect_outline);
        return NULL;
    }

    // assign data
    rect_outline->x = x;
    rect_outline->y = y;
    rect_outline->width = width;
    rect_outline->height = height;
    rect_outline->colour = colour;
    rect_outline->str = new_str;

    // exit
    return rect_outline;
}

// destroy routine for memory 
int rect_outline_destroy(Rect_Outline* rect_outline)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if(rect_outline == NULL) return FAIL_NULL_POINTER;

    // destroy memory
    free(rect_outline->str);
    free(rect_outline);

    // exit
    return SUCCESS;
}


// set colour to be printed
int rect_outline_set_colour(Rect_Outline* rect_outline, int colour)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (rect_outline == NULL) return FAIL_NULL_POINTER;

    // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    //assign data
    rect_outline->colour = colour;

    //exit
    return SUCCESS;
}

// set string to be printed
int rect_outline_set_str(Rect_Outline *rect_outline, const char *str)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (rect_outline == NULL) return FAIL_NULL_POINTER;

    // handle NULL str error
    if(str == NULL) return FAIL_NULL_STR;

    // create new string
    char* new_str = strdup(str);

    // handle string allocation error
    if (new_str == NULL) return FAIL_STRDUP;

    // destroy previous string memory
    free(rect_outline->str);

    // assign data
    rect_outline->str = new_str;

    //exit
    return SUCCESS;
}

// draw to ncurses screen
int rect_outline_refresh(const Rect_Outline *rect_outline)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (rect_outline == NULL) return FAIL_NULL_POINTER;

    // for rect_outline width
    for(int i = rect_outline->x; i < (rect_outline->x + rect_outline->width); i++)
    {
        // for rect_outline height
        for(int j = rect_outline->y; j < (rect_outline->y + rect_outline->height); j++)
        {
            // if on edge of rect
            if (i == 0 || i == rect_outline->width - 1 || j == 0 || j == rect_outline->height - 1)
            {
                // draw points
                int result = point(i, j, rect_outline->colour, rect_outline->str);

                // handle draw error
                if(result != SUCCESS) return result; 
            }
        }
    }

    // exit
    return SUCCESS;
}

// create, refresh then destroy (drawn on screen)
int rect_outline(int x, int y, int width, int height, int colour, const char *str)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

   // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    // handle NULL str error
    if (str == NULL) return FAIL_NULL_STR;

    // create pointer
    Rect_Outline* rect_outline = rect_outline_create(x, y, width, height, colour, str);

    // handle malloc error
    if (rect_outline == NULL) return FAIL_CREATE;

    // draw to screen
    int result = rect_outline_refresh(rect_outline);

    // free memory
    rect_outline_destroy(rect_outline);

    // exit
    return result;
}
