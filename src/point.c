#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "../headers/point.h"
#include "../headers/exit_codes.h"

// draw on screen
int point(int x, int y, int colour, const char *str)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL;
  
    // handle invalid colour error
     if (colour < 1) return FAIL;

    // handle NULL str error
    if (str == NULL) return FAIL;

    // get maximums from screen size
    int max_y = 0;
    int max_x = 0;
    getmaxyx(stdscr, max_y, max_x);

    // turn on colour
    int result = attron(COLOR_PAIR(colour));

    // handle colour attribute on error
    if(result == ERR) return FAIL;
  
    // calculate_coordinates
    int coord_x = (max_x / 2) + (x * 2);
    int coord_y = (max_y / 2) - y;

    // do not draw pointt if off screen
    if (coord_x < 0 || coord_x >= max_x) return SUCCESS;
    if (coord_y < 0 || coord_y >= max_y) return SUCCESS;

    // draw point on screen (translated to centre of screen for cartesian system)
    result = mvprintw(coord_y, coord_x, "%s", str);

    // handle draw error
    if(result == ERR) return FAIL;

    // turn off colour
    result = attroff(COLOR_PAIR(colour));

    // handle colour attribute off error
    if(result == ERR) return FAIL;

    // exit
    return SUCCESS;
}

// draw on screen (input is an int value)
int point_int(int x, int y, int colour, int value)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL;

    // handle invalid colour error
    if (colour < 1) return FAIL;

    // buffer to store string
    char buffer[32];

    // convert int to string
    int length = snprintf(buffer, sizeof(buffer), "%d", value);

    // handle string conversion error
    if (length < 0) return FAIL;

    // handle string truncation error
    if ((size_t)length >= sizeof(buffer)) return FAIL;

    // draw point to screen
    return point(x, y, colour, buffer);
}
