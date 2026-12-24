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


static void test_point_create_success(void** state)
{
    // create pointer
    Point* point = point_create(10, 11, VALID_COLOUR, VALID_STRING);

    // make assertions
    assert_non_null(point);
    assert_int_equal(point->x, 10);
    assert_int_equal(point->y, 11);
    assert_int_equal(point->colour, VALID_COLOUR);
    assert_string_equal(point->str, VALID_STRING);

    // free memory
    free(point->str);
    free(point);
    point = NULL;
}

static void test_point_create_invalid_colour_fail(void** state)
{
    // create pointer
    Point* point = point_create(10, 11, INVALID_COLOUR, VALID_STRING);

    // make assertions
    assert_null(point);
}

static void test_point_create_null_str_fail(void** state)
{
    // create pointer
    Point* point = point_create(10, 11, VALID_COLOUR, NULL);

    // make assertions
    assert_null(point);
}

static void test_point_move_success(void** state)
{
    // create pointer
    Point* point = point_create(10, 20, VALID_COLOUR, VALID_STRING);

    // run function
    int return_code = point_move(point, 5, -5);

    // make assertions
    assert_int_equal(return_code, SUCCESS);
    assert_int_equal(point->x, 15);
    assert_int_equal(point->y, 15);

    // run function
    return_code = point_move(point, -5, 5);

    // make assertions
    assert_int_equal(return_code, SUCCESS);
    assert_int_equal(point->x, 10);
    assert_int_equal(point->y, 20);

    // free memory
    free(point->str);
    free(point);
    point = NULL;
}

static void test_point_move_null_fail(void** state)
{
    // run function
    int return_code = point_move(NULL, 5, -5);

    // make assertions
    assert_int_equal(return_code, FAIL);
 }

static void test_point_set_success(void** state)
{
    // create pointer
    Point* point = point_create(10, 20, VALID_COLOUR, VALID_STRING);

    // run function
    int return_code = point_set(point, 30, -30);

    // make assertions
    assert_int_equal(return_code, SUCCESS);
    assert_int_equal(point->x, 30);
    assert_int_equal(point->y, -30);

    // run function
    return_code = point_set(point, -30, 30);

    // make assertions
    assert_int_equal(return_code, SUCCESS);
    assert_int_equal(point->x, -30);
    assert_int_equal(point->y, 30);

    // free memory
    free(point->str);
    free(point);
    point = NULL;
}

static void test_point_set_null_fail(void** state)
{
    // run function
    int return_code = point_set(NULL, 5, -5);

    // make assertions
    assert_int_equal(return_code, FAIL);
}

static void test_point_refresh_null_fail(void** state)
{
    // run function
    int return_code = point_refresh(NULL);

    // make assertions
    assert_int_equal(return_code, FAIL);
}

static void test_point_invalid_colour_fail(void** state)
{
    // run function
    int return_code = point(10, 11, INVALID_COLOUR, VALID_STRING);

    // make assertions
    assert_int_equal(return_code, FAIL);
}

static void test_point_null_str_fail(void** state)
{
    // run function
    int return_code = point(10, 11, VALID_COLOUR, NULL);

    // make assertions
    assert_int_equal(return_code, FAIL);
}

int main(void)
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_point_create_success),
        cmocka_unit_test(test_point_create_invalid_colour_fail),
        cmocka_unit_test(test_point_create_null_str_fail),

        cmocka_unit_test(test_point_move_success),
        cmocka_unit_test(test_point_move_null_fail),

        cmocka_unit_test(test_point_set_success),
        cmocka_unit_test(test_point_set_null_fail),

        cmocka_unit_test(test_point_refresh_null_fail),
        
        cmocka_unit_test(test_point_null_str_fail),
        cmocka_unit_test(test_point_invalid_colour_fail),

    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
