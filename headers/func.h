#ifndef FUNC_H_
#define FUNC_H_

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
int func_destroy(Func* func);

// set function pointer of func to be printed
int func_set_function(Func* func, Function function);

// set colour to be printed 
int func_set_colour(Func* func, int colour);

// set string to be printed 
int func_set_str(Func* func, const char* str);

// draw on ncurses screen
int func_refresh(const Func* func);

// create, refresh then destroy (drawn on the screen)
int func(Function function, int colour, const char* str);

#endif // FUNC_H_
