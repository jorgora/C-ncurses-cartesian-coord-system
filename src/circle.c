#include <ncurses.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "../headers/point.h"
#include "../headers/circle.h"

// exit codes
 #define FAIL -1
#define SUCCESS 0

//create routine in memory
Circle* circle_create(int x, int y, int radius, int colour, const char* str)
{
    // handle invalid colour error
    if(colour < 1) return NULL;

    // handle NULL str error
    if(str == NULL) return NULL;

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

int circle_has_coordinate(const Circle* circle, int x, int y)
{
     // handle NULL pointer error
    if (circle == NULL) return FAIL;

    int horizontal_distance_from_centre = x - circle->x;
    int vertical_distance_from_centre = y - circle->y;
   
    return pow(horizontal_distance_from_centre,  2) + pow(vertical_distance_from_centre, 2) <= pow(circle->radius, 2);
}

//draw to ncurses screen (NOT WORKING)
int circle_refresh(const Circle* circle)
{
    // handle NULL pointer error
    if (circle == NULL) return FAIL;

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
                point(i, j, circle->colour, circle->str);

            }
        }
    }

    // exit
    return SUCCESS;
}

//create, refresh then destroy (draw to screen)
int circle(int x, int y, int radius, int colour, const char *str)
{
    // handle invalid colour error
     if (colour < 1) return FAIL;

    // handle NULL str error
    if (str == NULL) return FAIL;
    
    // create pointer
    Circle *circle = circle_create(x, y, radius, colour, str);

    // handle malloc error
    if (circle == NULL) return FAIL;

    // draw to screen
    circle_refresh(circle);

    // free memory
    free(circle->str);
    free(circle);
    circle = NULL;

    // exit
    return SUCCESS;
}

