#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "../headers/circle.h"

#define FAIL -1
#define SUCCESS 0

#define VALID_COLOUR 1
#define INVALID_COLOUR -1

#define VALID_STRING "tt"


// ensure points get created
static void test_circle_create_success(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // create pointer
    Circle* circle = circle_create(10, 11, 12, VALID_COLOUR, VALID_STRING);

    // make assertions
    assert_non_null(circle);
    assert_int_equal(circle->x, 10);
    assert_int_equal(circle->y, 11);
    assert_int_equal(circle->radius, 12);
    assert_int_equal(circle->colour, VALID_COLOUR);
    assert_string_equal(circle->str, VALID_STRING);

    // free memory
    free(circle->str);
    free(circle);
    circle = NULL;
}


static void test_circle_create_invalid_colour_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // create pointer
    Circle* circle = circle_create(10, 20, 4, INVALID_COLOUR, VALID_STRING);

    // make assertions
    assert_null(circle);
}

static void test_circle_create_null_str_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // create pointer
    Circle* circle = circle_create(10, 20, 4, VALID_COLOUR, NULL);

    // make assertions
    assert_null(circle);
}

int main(void)
{
  const struct CMUnitTest tests[] = {
      cmocka_unit_test(test_circle_create_success),
      cmocka_unit_test(test_circle_create_invalid_colour_fail),
      cmocka_unit_test(test_circle_create_null_str_fail),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
