#ifndef FUNC_H_
#define FUNC_H_

#include "exit_codes.h"

typedef double (*Function) (double);

typedef struct
{
    Function function;
    int colour;
    char* str;
} Func;

// create routine for memory
Func* func_create(Function function, int colour, const char* str);

// destroy rountine for memory
Exit_Code func_destroy(Func* func);

// set function pointer of func to be printed
Exit_Code func_set_function(Func* func, Function function);

// set colour to be printed 
Exit_Code func_set_colour(Func* func, int colour);

// set string to be printed 
Exit_Code func_set_str(Func* func, const char* str);

// draw on ncurses screen
Exit_Code func_refresh(const Func* func);

// create, refresh then destroy (drawn on the screen)
Exit_Code func(Function function, int colour, const char* str);

#endif // FUNC_H_
