#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include <stdlib.h>
#include <unistd.h>

#include "../../src/lib/string_utils.c"

static void test_split_string(void)
{
    char line[] = "hello,world,from,mars";
    int count;
    char **tokens = split_string(line, ",", &count);
    CU_ASSERT_PTR_NOT_NULL(tokens);
    CU_ASSERT_EQUAL(count, 4);
    CU_ASSERT_STRING_EQUAL(tokens[0], "hello")
    CU_ASSERT_STRING_EQUAL(tokens[1], "world")
    CU_ASSERT_STRING_EQUAL(tokens[2], "from")
    CU_ASSERT_STRING_EQUAL(tokens[3], "mars")

    free(tokens);
}

int main()
{
    CU_initialize_registry();
    CU_pSuite suite = CU_add_suite("StringUtilsTestSuite", 0, 0);
    CU_add_test(suite, "split", test_split_string);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return 0;
}
