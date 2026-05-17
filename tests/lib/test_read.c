#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../../src/lib/read.c"

static char *write_tmpfile(const char *contents)
{
    char template[] = "/tmp/test_XXXXXX";
    int fd = mkstemp(template);
    if (fd == -1)
        return NULL;

    FILE *f = fdopen(fd, "w");
    if (!f)
    {
        close(fd);
        return NULL;
    }

    fputs(contents, f);
    fclose(f);
    return strdup(template);
}

static void test_multi_line(void)
{
    char *path = write_tmpfile("p1\np2\np3");
    CU_ASSERT_PTR_NOT_NULL(path);

    int count;
    char **lines = read_lines_from_file(path, &count);
    CU_ASSERT_PTR_NOT_NULL(lines);
    CU_ASSERT_EQUAL(count, 3);
    CU_ASSERT_STRING_EQUAL(lines[0], "p1");
    CU_ASSERT_STRING_EQUAL(lines[1], "p2");
    CU_ASSERT_STRING_EQUAL(lines[2], "p3");

    for (int i = 0; i < count; i++)
        free(lines[i]);
    free(lines);
    remove(path);
    free(path);
}

static void test_no_trailing_newline(void)
{
    char *path = write_tmpfile("hello\nworld");
    CU_ASSERT_PTR_NOT_NULL(path);

    int count;
    char **lines = read_lines_from_file(path, &count);
    CU_ASSERT_PTR_NOT_NULL(lines);
    CU_ASSERT_EQUAL(count, 2);
    CU_ASSERT_STRING_EQUAL(lines[0], "hello");
    CU_ASSERT_STRING_EQUAL(lines[1], "world");

    for (int i = 0; i < count; i++)
        free(lines[i]);
    free(lines);
    remove(path);
    free(path);
}

static void test_empty_file(void)
{
    char *path = write_tmpfile("");
    CU_ASSERT_PTR_NOT_NULL(path);

    int count;
    char **lines = read_lines_from_file(path, &count);
    CU_ASSERT_PTR_NOT_NULL(lines);
    CU_ASSERT_EQUAL(count, 0);

    free(lines);
    remove(path);
    free(path);
}

static void test_nonexistent_file(void)
{
    int count;
    char **lines = read_lines_from_file("/nonexistent/file", &count);
    CU_ASSERT_PTR_NULL(lines);
}

int main()
{
    CU_initialize_registry();
    CU_pSuite suite = CU_add_suite("ReadTestSuite", 0, 0);
    CU_add_test(suite, "multi line with trailing newline", test_multi_line);
    CU_add_test(suite, "no trailing newline", test_no_trailing_newline);
    CU_add_test(suite, "empty file", test_empty_file);
    CU_add_test(suite, "nonexistent file returns NULL", test_nonexistent_file);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return 0;
}