#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "../headers/rect_outline.h"

#define FAIL -1
#define SUCCESS 0

// ensure points get created
static void test_rect_outline_create_success(void **state)
{
    // create pointer
    Rect_Outline* rect_outline = rect_outline_create(10, 11, 12, 13, 1, "tt" );

    // make assertions
    assert_non_null(rect_outline);
    assert_int_equal(rect_outline->x, 10);
    assert_int_equal(rect_outline->y, 11);
    assert_int_equal(rect_outline->width, 12);
    assert_int_equal(rect_outline->height, 13);
    assert_int_equal(rect_outline->colour, 1);
    assert_string_equal(rect_outline->str, "tt");

    // free memory
    free(rect_outline->str);
    free(rect_outline);
    rect_outline = NULL;
}

static void test_rect_outline_create_invalid_colour_fail(void** state)
{
    // create pointer
    Rect_Outline* rect_outline = rect_outline_create(10, 11, 12, 13, -1, "tt");

    // make assertions
    assert_null(rect_outline);
}

static void test_rect_outline_create_null_str_fail(void** state)
{
    // create pointer
    Rect_Outline* rect_outline = rect_outline_create(10, 11, 12, 13, 1, NULL);

    // make assertions
    assert_null(rect_outline);
}


int main(void)
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_rect_outline_create_success),
        cmocka_unit_test(test_rect_outline_create_invalid_colour_fail),
        cmocka_unit_test(test_rect_outline_create_null_str_fail),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}



