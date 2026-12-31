
#include <ncurses.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "../headers/circle_outline.h"
#include "../headers/point.h"
#include "../headers/exit_codes.h"

//create routine in memory
Circle_Outline* circle_outline_create(int x, int y, int radius, int colour, const char* str)
{
    // handle invalid colour error
    if(colour < 1) return NULL;

    // handle NULL str error
    if(str == NULL) return NULL;

    // create pointer
    Circle_Outline* circle_outline = malloc(sizeof(Circle_Outline));
    
    // handle malloc error 
    if(circle_outline == NULL) return NULL;

    // create new string
    char* new_str = strdup(str);

    // handle string allocation error
    if (new_str == NULL)
    {
        free(circle_outline);
        return NULL;
    }

    // assign data 
    circle_outline->x = x;
    circle_outline->y = y;
    circle_outline->radius = radius;
    circle_outline->colour = colour;
    circle_outline->str = new_str;

    // exit
    return circle_outline;
}

// destroy routine for memory 
int circle_outline_destroy(Circle_Outline* circle_outline)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;
  
    // handle NULL pointer error
    if(circle_outline == NULL) return FAIL_NULL_POINTER;

    // destroy memory
    free(circle_outline->str);
    free(circle_outline);

    // exit
    return SUCCESS;
}


static int circle_outline_has_coordinate(const Circle_Outline* circle_outline, int x, int y)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;
  
     // handle NULL pointer error
    if (circle_outline == NULL) return FAIL_NULL_POINTER;

    int horizontal_distance_from_centre = x - circle_outline->x;
    int vertical_distance_from_centre = y - circle_outline->y;
   
    return pow(horizontal_distance_from_centre,  2) + pow(vertical_distance_from_centre, 2) <= pow(circle_outline->radius, 2) * 2;
}

//draw to ncurses screen (NOT WORKING)
int circle_outline_refresh(const Circle_Outline* circle_outline)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;
  
    // handle NULL pointer error
    if (circle_outline == NULL) return FAIL_NULL_POINTER;

    // for circle radius x
    for(int i = circle_outline->x - circle_outline->radius; i <= circle_outline->x + circle_outline->radius; i++)
    {
        // for circle radius y
        for(int j = circle_outline->y - circle_outline->radius; j <=  circle_outline->y + circle_outline->radius; j++)
        {
            // if point within the circle outline
            if(circle_outline_has_coordinate(circle_outline, i, j))
            {
                if(i >= circle_outline->x + circle_outline->radius || j >= circle_outline->y + circle_outline->radius)
                {
                    // draw points
                    int result = point(i, j, circle_outline->colour, circle_outline->str);

                    // handle draw error
                    if(result != SUCCESS) return result;
                }
            }
        }
    }

    // exit
    return SUCCESS;
}

//create, refresh then destroy (draw to screen)
int circle_outline(int x, int y, int radius, int colour, const char *str)
{
     // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;
  
    // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    // handle NULL str error
    if (str == NULL) return FAIL_NULL_STR;
    
    // create pointer
    Circle_Outline *circle_outline = circle_outline_create(x, y, radius, colour, str);

    // handle malloc error
    if (circle_outline == NULL) return FAIL_CREATE;

    // draw to screen
    int result = circle_outline_refresh(circle_outline);

    // free memory
    circle_outline_destroy(circle_outline);

    // exit
    return result;
}


