#ifndef EXIT_CODES_H_
#define EXIT_CODES_H_

typedef enum
{
    // successful execution
    SUCCESS = 0,

    // invalid arg errors
    FAIL_NULL_POINTER = -1,
    FAIL_NULL_STR = -2,
    FAIL_NULL_FUNCTION = -3,
    FAIL_INVALID_COLOUR = -4,
    FAIL_INVALID_RADIUS = -5,
    FAIL_INVALID_DIMENSIONS = -6,
    FAIL_INVALID_LENGTH = -7,

    // memory errors
    FAIL_MALLOC = -10,
    FAIL_STRDUP = -11,
    FAIL_CREATE = -12,

    // ncurses errors
    FAIL_NO_NCURSES = -20,
    FAIL_COLOUR_UNSUPPORTED = -21,
    FAIL_START_COLOUR = -22,
    FAIL_INIT_PAIR = -23,
    FAIL_ATTRON = -24,
    FAIL_ATTROFF = -25,
    FAIL_DRAW = -26,
    FAIL_REFRESH = -27,
    FAIL_ENDWIN = -28,
    FAIL_SCREEN_SIZE = -29,

    // str errors
    FAIL_STR_CONVERSION = -30,
    FAIL_STR_TRUNCATED = -31,

    // math errors
    FAIL_INTEGER_OVERFLOW = -40,
} Exit_Code;

#endif
