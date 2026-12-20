#pragma once
#include <stdio.h>

#define CHECK(condition) if(!(condition)){ fprintf(stderr, "  fail %s:%d: %s\n", __FILE__, __LINE__, #condition); return 1; }
#define COUNT_OF(array) (sizeof(array)/sizeof((array)[0]))
#define TEST_SEED 42
#define TEST_TMP_FILE "build/test_tmp.csv"

int test_publication_run(void);
int test_vector_run(void);
int test_generator_run(void);
int test_sort_run(void);
int test_csv_run(void);
int test_table_run(void);
int test_args_run(void);