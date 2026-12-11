#include <stdio.h>
#include "test.h"

static int run_suite(char *name, int (*suite)(void))
{
    int failed = suite();

    printf("%-12s %s\n", name, failed == 0 ? "OK" : "FAILED");
    return failed;
}

int main(void)
{
    int failed = 0;

    failed += run_suite("publication",test_publication_run);

    if (failed != 0) {
        fprintf(stderr, "%d test(s) failed\n", failed);
        return 1;
    }
    printf("All tests passed\n");
    return 0;
}