#include <stdlib.h>
#include <string.h>
#include "test.h"
#include "generator.h"
#include "table.h"

#define TABLE_TEST_COUNT 20
#define TABLE_EXTRA_LINES 4

static int test_print(void){
    vector_t *v;
    FILE *f;
    char line[CSV_LINE_SIZE];
    size_t cnt = 0;
    CHECK(!vector_create(&v));
    srand(TEST_SEED);
    CHECK(!generator_generate(v, TABLE_TEST_COUNT));
    f = fopen(TEST_TMP_FILE, "w+");
    CHECK(f);
    table_print(f, v);
    rewind(f);
    while(fgets(line, sizeof(line), f)){
        CHECK(strlen(line)==TABLE_WIDTH+1);
        cnt++;
    }
    fclose(f);
    remove(TEST_TMP_FILE);
    CHECK(cnt==TABLE_TEST_COUNT+TABLE_EXTRA_LINES);
    vector_destroy(v);
    return 0;
}

int test_table_run(void){
    int cnt = 0;
    cnt += test_print();
    return cnt;
}