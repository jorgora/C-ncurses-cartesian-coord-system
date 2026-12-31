#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "../headers/cross.h"

#define FAIL -1
#define SUCCESS 0


#define VALID_COLOUR 1
#define INVALID_COLOUR -1

// ensure points get created
static void test_cross_create_success(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // create pointer
    Cross* cross = cross_create(10, 11, VALID_COLOUR);

    // make assertions
    assert_non_null(cross);
    assert_int_equal(cross->x, 10);
    assert_int_equal(cross->y, 11);
    assert_int_equal(cross->colour, VALID_COLOUR);

    // free memory
    free(cross);
    cross = NULL;
}


static void test_cross_create_invalid_colour_fail(void** state)
{
    // remove compiler warning (unused state)
    (void)state;

    // create poiinter
    Cross* cross = cross_create(10, 11, INVALID_COLOUR);

    // make assertions
    assert_null(cross);
}


int main(void)
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_cross_create_success),
        cmocka_unit_test(test_cross_create_invalid_colour_fail),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}

