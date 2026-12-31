#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "../headers/point.h"
#include "../headers/rect.h"
#include "../headers/exit_codes.h"

// create routine for memory
Rect *rect_create(int x, int y, int width, int height, int colour, const char *str)
{
   // handle invalid colour error
    if (colour < 1) return NULL;

    // handle NULL str error
    if (str == NULL) return NULL;

    // create pointer
    Rect *rect = malloc(sizeof(Rect));

    // handle malloc error
    if (rect == NULL) return NULL;

      // create new string
    char* new_str = strdup(str);

    // handle string allocation error
    if (new_str == NULL)
    {
        free(rect);
        return NULL;
    }
  
    // assign data
    rect->x = x;
    rect->y = y;
    rect->width = width;
    rect->height = height;
    rect->colour = colour;
    rect->str = new_str;

    //exit
    return rect;
}

// destroy routine for memory 
int rect_destroy(Rect* rect)
{
    // handle NULL pointer error
    if(rect == NULL) return FAIL_NULL_PASSED;

    // destroy memory
    free(rect->str);
    free(rect);

    // exit
    return SUCCESS;
}

// set colour to be printed
int rect_set_colour(Rect* rect, int colour)
{
    // handle NULL pointer error
    if (rect == NULL) return FAIL_NULL_PASSED;

   // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    //assign data
    rect->colour = colour;

    //exit
    return SUCCESS;
}

// set string to be printed
int rect_set_str(Rect *rect, const char *str)
{
    // handle NULL pointer error
    if (rect == NULL) return FAIL_NULL_PASSED;

    // handle NULL str error
    if(str == NULL) return FAIL_NULL_STR;
  
    // create new string
    char* new_str = strdup(str);

    // handle string allocation error
    if (new_str == NULL) return FAIL_STRDUP;

    // destroy previous string memory
    free(rect->str);

    // assign data
    rect->str = new_str;

    //exit
    return SUCCESS;
}

// draw to ncurses screen
int rect_refresh(const Rect *rect)
{
    // handle NULL pointer error
    if (rect == NULL) return FAIL_NULL_PASSED;
  
    int x_direction = 1;
    int y_direction = 1;

    // determine drawing direction
    if (rect->width < 0)
    {
        x_direction = -1;
    }

    if (rect->height < 0)
    {
        y_direction = -1;
    }

    // for rect width
    for (int i = 0; i < abs(rect->width); i++)
    {
        // for rect height
        for (int j = 0; j < abs(rect->height); j++)
        {
            int x = rect->x + (i * x_direction);
            int y = rect->y + (j * y_direction);

            int result = point(x, y, rect->colour, rect->str);

            if(result == FAIL_DRAW) return FAIL_DRAW;
        }
    }

    // exit
    return SUCCESS;
}

// create, refresh then destroy (drawn on screen)
int rect(int x, int y, int width, int height, int colour, const char *str)
{
   // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    // handle NULL str error
    if (str == NULL) return FAIL_NULL_STR;

    // create pointer
    Rect *rect = rect_create(x, y, width, height, colour, str);

    // handle malloc error
    if (rect == NULL) return FAIL_NULL_CREATE;

    // draw to screen
    int result = rect_refresh(rect);

    // free memory
    rect_destroy(rect);

    // handle refresh fail
    if (result == FAIL_DRAW) return FAIL_DRAW;

    // exit
    return SUCCESS;
}
