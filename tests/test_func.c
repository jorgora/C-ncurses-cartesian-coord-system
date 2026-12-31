#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "../headers/func.h"

#define FAIL -1
#define SUCCESS 0

#define VALID_COLOUR 1
#define INVALID_COLOUR -1

#define VALID_STRING "tt"


static double square(double x)
{
    return x * x; 
}

// ensure points get created
static void test_func_create_success(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // create pointer
    Func* func = func_create(square, VALID_COLOUR, VALID_STRING);

    // make assertions
    assert_non_null(func);
    assert_int_equal(func->colour, VALID_COLOUR);
    assert_string_equal(func->str, VALID_STRING);

    // free memory
    free(func->str);
    free(func);
    func = NULL;
}

static void test_func_create_invalid_colour_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

   // create pointer
    Func* func = func_create(square, INVALID_COLOUR, VALID_STRING);

    // make assertions
    assert_null(func);
}

static void test_func_create_null_str_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

   // create pointer
    Func* func = func_create(square, VALID_COLOUR, NULL);

    // make assertions
    assert_null(func);
}


int main(void)
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_func_create_success),
        cmocka_unit_test(test_func_create_invalid_colour_fail),
        cmocka_unit_test(test_func_create_null_str_fail),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}



