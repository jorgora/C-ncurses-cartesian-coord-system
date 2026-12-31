#include <ncurses.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "../headers/func.h"
#include "../headers/point.h"
#include "../headers/exit_codes.h"

// create routine in memory
Func* func_create(Function function, int colour, const char* str)
{
    // handle NULL function error
    if(function == NULL) return NULL;

    // handle invalid colour error
    if(colour < 1) return NULL;

    // handle NULL str error
    if(str == NULL) return NULL;

    // create pointer
    Func* func = malloc(sizeof(Func));

    // handle malloc error 
    if(func == NULL) return NULL;

    // create new string
    char* new_str = strdup(str);

    // handle string allocation error
    if (new_str == NULL)
    {
        free(func);
        return NULL;
    }

    // assign data
    func->function = function;
    func->colour = colour;
    func->str = new_str;

    // exit
    return func;
}

// destroy routine for memory 
int func_destroy(Func* func)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if(func == NULL) return FAIL_NULL_POINTER;

    // destroy memory
    free(func->str);
    free(func);

    // exit
    return SUCCESS;
}


// set function pointer of func to be printed
int func_set_function(Func* func, Function function)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (func == NULL) return FAIL_NULL_POINTER;

    // handle NULL function error
    if (function == NULL) return FAIL_NULL_FUNCTION;

    // assign data
    func->function = function;

    // exit
    return SUCCESS;
}

// set colour to be printed to screen
int func_set_colour(Func* func, int colour)
{
     // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (func == NULL) return FAIL_NULL_POINTER;

    // handle invalid colour error
     if (colour < 1) return FAIL_INVALID_COLOUR;

    // assign data
    func->colour = colour;

    // exit
    return SUCCESS;
}


// set string to be printed to screen
int func_set_str(Func* func, const char* str)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (func == NULL) return FAIL_NULL_POINTER;

    // handle NULL str error
    if(str == NULL) return FAIL_NULL_STR;

    // create new string
    char* new_str = strdup(str);

    // handle string allocation error
    if (new_str == NULL) return FAIL_STRDUP;

    // destroy previous string memory
    free(func->str);

    // assign data
    func->str = new_str;

    // exit
    return SUCCESS;
}

// draw on ncurse screen
int func_refresh(const Func* func)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL pointer error
    if (func == NULL) return FAIL_NULL_POINTER;

    // handle NULL function error
    if (func->function == NULL) return FAIL_NULL_FUNCTION;

    // get maximums from screen size
    int max_y = 0;
    int max_x = 0;
    getmaxyx(stdscr, max_y, max_x);

    // what is the minimum X (set to -100 to be well off screen) (consider changing)
    #define NEGATIVE_X_MINIMUM  -159
    
    // from defined minimum to screen maximum
    for(int i = NEGATIVE_X_MINIMUM; i <= max_x; i++)
    {
        // draw points
        int result = point(i, (int)floor(func->function(i)), func->colour, func->str);

        // handle draw error
        if(result != SUCCESS) return result;
    }

    // exit
    return SUCCESS;
}

// create, refresh then destroy (drawn on the screen)
int func(Function function, int colour, const char *str)
{
    // handle uninitialised ncurses error
    if (stdscr == NULL) return FAIL_NO_NCURSES;

    // handle NULL function error
    if (function == NULL) return FAIL_NULL_POINTER;
  
    // handle invalid colour error
    if (colour < 1) return FAIL_INVALID_COLOUR;

    // handle NULL str error
    if (str == NULL) return FAIL_NULL_STR;
    
    // create pointer
    Func *func = func_create(function, colour, str);

    // handle malloc error
    if (func == NULL) return FAIL_CREATE;

    // draw to screen
    int result = func_refresh(func);

    // free memory
    func_destroy(func);

    // exit
    return result;
}
