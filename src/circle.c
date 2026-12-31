#include <ncurses.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#include "../headers/point.h"
#include "../headers/circle.h"
#include "../headers/exit_codes.h"


//create routine in memory
Circle* circle_create(int x, int y, int radius, int colour, const char* str)
{
    // handle invalid colour error
    if(colour < 1) return NULL;

    // handle NULL str error
    if(str == NULL) return NULL;

    // handle negative radius error
    if (radius < 0) return NULL;

    // create pointer
    Circle* circle = malloc(sizeof(Circle));
    
    // handle malloc error 
    if(circle== NULL) return NULL;

    // create new string
    char* new_str = strdup(str);

      // handle string allocation error
    if (new_str == NULL)
    {
        free(circle);
        return NULL;
    }

    // assign data 
    circle->x = x;
    circle->y = y;
    circle->radius = radius;
    circle->colour = colour;
    circle->str = new_str;

    // exit
    return circle;
}

// destroy routine for memory 
int circle_destroy(Circle* circle)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if(circle == NULL) return FAIL_NULL_POINTER;

    // destroy memory
    free(circle->str);
    free(circle);

    // exit
    return SUCCESS;
}

static int circle_has_coordinate(const Circle* circle, int x, int y)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (circle == NULL) return false;

    int horizontal_distance_from_centre = x - circle->x;
    int vertical_distance_from_centre = y - circle->y;
   
    return pow(horizontal_distance_from_centre,  2) + pow(vertical_distance_from_centre, 2) <= pow(circle->radius, 2);
}

//draw to ncurses screen (NOT WORKING)
int circle_refresh(const Circle* circle)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (circle == NULL) return FAIL_NULL_POINTER;

    // for circle radius x
    for(int i = circle->x - circle->radius; i <= circle->x + circle->radius; i++)
    {
        // for circle radius y
        for(int j = circle->y - circle->radius; j <=  circle->y + circle->radius; j++)
        {
            // if point within the circle
            if(circle_has_coordinate(circle, i, j))
            {
                // draw points
                int result = point(i, j, circle->colour, circle->str);

                // handle draw error
                if(result != SUCCESS) return result; 
            }
        }
    }

    // exit
    return SUCCESS;
}

//create, refresh then destroy (draw to screen)
int circle(int x, int y, int radius, int colour, const char *str)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;
  
    // handle invalid colour error
     if (colour < 1) return FAIL_INVALID_COLOUR;

    // handle NULL str error
    if (str == NULL) return FAIL_NULL_STR;
    
    // create pointer
    Circle *circle = circle_create(x, y, radius, colour, str);

    // handle malloc error
    if (circle == NULL) return FAIL_CREATE;

    // draw to screen
    int result = circle_refresh(circle);

    // free memory
    circle_destroy(circle);

    // exit
    return result;
}
