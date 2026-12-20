#include <stdio.h>
#include "test.h"

static int run_suite(char *name, int (*suite)(void)){
    int res;
    res = suite();
    printf("%-12s %s\n", name, res==0 ? "OK" : "FAILED");
    return res;
}

int main(void){
    int cnt = 0;
    cnt += run_suite("publication", test_publication_run);
    cnt += run_suite("vector", test_vector_run);
    cnt += run_suite("generator", test_generator_run);
    cnt += run_suite("sort", test_sort_run);
    cnt += run_suite("csv", test_csv_run);
    cnt += run_suite("table", test_table_run);
    cnt += run_suite("args", test_args_run);
    if(cnt){
        fprintf(stderr, "%d tests failed\n", cnt);
        return 1;
    }
    printf("all tests passed\n");
    return 0;
}