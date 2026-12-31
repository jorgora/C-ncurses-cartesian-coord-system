#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>
#include <ncurses.h>

#include "../headers/point.h"
#include "../headers/exit_codes.h"

#define VALID_COLOUR 1
#define INVALID_COLOUR -1

#define VALID_STRING "tt"


static void test_point_invalid_colour_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // start ncurses
    initscr();

    // run function
    Exit_Code exit_code = point(10, 11, INVALID_COLOUR, VALID_STRING);

    // end ncurses
    endwin();
 
    // make assertions
    assert_int_equal(exit_code, FAIL_INVALID_COLOUR);
}

static void test_point_null_str_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // start ncurses
    initscr();

    // run function
    int return_code = point(10, 11, VALID_COLOUR, NULL);

    // end ncurses
    endwin();

    // make assertions
    assert_int_equal(return_code, FAIL_NULL_STR);
}

static void test_point_int_invalid_colour_fail(void** state)
{
     // remove compiler warning (unused state)
    (void)state;

   // start ncurses
    initscr();
  
    // run function
    int return_code = point_int(10, 11, INVALID_COLOUR, 1);

    // end ncurses
    endwin();

    // make assertions
    assert_int_equal(return_code, FAIL_INVALID_COLOUR);
}

int main(void)
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_point_invalid_colour_fail),
        cmocka_unit_test(test_point_null_str_fail),

        cmocka_unit_test(test_point_int_invalid_colour_fail),


    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
