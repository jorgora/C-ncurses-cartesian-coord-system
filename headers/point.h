#ifndef POINT_H_
#define POINT_H_

#include "exit_codes.h"

// create, refresh then destroy (drawn on screen)
Exit_Code point(int x, int y, int colour, const char* str);

// create, refresh then destroy (drawn on screen) for int vals
Exit_Code point_int(int x, int y, int colour, int value);

#endif // POINT_H_
