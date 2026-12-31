#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "../headers/point.h"

#define FAIL -1
#define SUCCESS 0

#define VALID_COLOUR 1
#define INVALID_COLOUR -1

#define VALID_STRING "tt"


static void test_point_invalid_colour_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // run function
    int return_code = point(10, 11, INVALID_COLOUR, VALID_STRING);

    // make assertions
    assert_int_equal(return_code, FAIL);
}

static void test_point_null_str_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // run function
    int return_code = point(10, 11, VALID_COLOUR, NULL);

    // make assertions
    assert_int_equal(return_code, FAIL);
}

static void test_point_int_invalid_colour_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // run function
    int return_code = point_int(10, 11, INVALID_COLOUR, 1);

    // make assertions
    assert_int_equal(return_code, FAIL);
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
