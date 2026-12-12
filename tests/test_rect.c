#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "../headers/rect.h"

#define FAIL -1
#define SUCCESS 0

// ensure points get created
static void test_rect_create_success(void** state)
{
    // create pointer
    Rect* rect = rect_create(10, 11, 12, 13, 1, "tt" );

    // make assertions
    assert_non_null(rect);
    assert_int_equal(rect->x, 10);
    assert_int_equal(rect->y, 11);
    assert_int_equal(rect->width, 12);
    assert_int_equal(rect->height, 13);
    assert_int_equal(rect->colour, 1);
    assert_string_equal(rect->str, "tt");

    // free memory
    free(rect->str);
    free(rect);
    rect = NULL;
}

static void test_rect_create_invalid_colour_fail(void** state)
{
    // create poiinter
    Rect* rect = rect_create(10, 11, 12, 13, -1, "tt");

    // make assertions
    assert_null(rect);
}

static void test_rect_create_null_str_fail(void** state)
{
    // create pointer
    Rect* rect = rect_create(10, 11, 12, 13, 1, NULL);

    // make assertions
    assert_null(rect);
}


int main(void)
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_rect_create_success),
        cmocka_unit_test(test_rect_create_invalid_colour_fail),
        cmocka_unit_test(test_rect_create_null_str_fail),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}

