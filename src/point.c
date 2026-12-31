#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#include "../headers/point.h"
#include "../headers/exit_codes.h"

// draw on screen
int point(int x, int y, int colour, const char *str)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;
  
    // handle invalid colour error
     if (colour < 1) return FAIL_INVALID_COLOUR;

    // handle NULL str error
    if (str == NULL) return FAIL_NULL_STR;

    // get maximums from screen size
    int max_y = 0;
    int max_x = 0;
    getmaxyx(stdscr, max_y, max_x);

  
    // calculate_coordinates
    int coord_x = (max_x / 2) + (x * 2);
    int coord_y = (max_y / 2) - y;

    // do not draw pointt if off screen
    if (coord_x < 0 || coord_x >= max_x) return SUCCESS;
    if (coord_y < 0 || coord_y >= max_y) return SUCCESS;

      // turn on colour
    int result = attron(COLOR_PAIR(colour));

    // handle colour attribute on error
    if(result == ERR) return FAIL_COLOUR_ATTRIBUTE_ON_ERROR;

    // draw point on screen (translated to centre of screen for cartesian system)
    result = mvaddnstr(coord_y, coord_x, str, max_x - coord_x);

    // handle draw error
    if(result == ERR) return FAIL_DRAW;

    // turn off colour
    result = attroff(COLOR_PAIR(colour));

    // handle colour attribute off error
    if(result == ERR) return FAIL_COLOUR_ATTRIBUTE_OFF_ERROR;

    // exit
    return SUCCESS;
}

// draw on screen (input is an int value)
int point_int(int x, int y, int colour, int value)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    // buffer to store string
    char buffer[32];

    // convert int to string
    int length = snprintf(buffer, sizeof(buffer), "%d", value);

    // handle string conversion error
    if (length < 0) return FAIL_STR_CONVERSION;

    // handle string truncation error
    if ((size_t)length >= sizeof(buffer)) return FAIL_STR_BUFFER_OVERFLOW;

    // draw point to screen
    return point(x, y, colour, buffer);
}
