#include <stdlib.h>
#include "test.h"
#include "generator.h"
#include "sort.h"

#define SORT_COUNT 300

static bool is_sorted(vector_t *v, comparator_t cmp, bool desc){
    size_t i;
    for(i=0; i+1<vector_size(v); i++){
        if(!desc&&cmp(vector_get(v, i), vector_get(v, i+1))>0)
            return false;
        if(desc&&cmp(vector_get(v, i), vector_get(v, i+1))<0)
            return false;
    }
    return true;
}

static int test_comb(void){
    vector_t *v;
    CHECK(!vector_create(&v));
    sort_comb(v, publication_cmp_year, false);
    CHECK(vector_size(v)==0);
    srand(TEST_SEED);
    CHECK(!generator_generate(v, SORT_COUNT));
    sort_comb(v, publication_cmp_year, false);
    CHECK(is_sorted(v, publication_cmp_year, false));
    sort_comb(v, publication_cmp_author, true);
    CHECK(is_sorted(v, publication_cmp_author, true));
    vector_destroy(v);
    return 0;
}

int test_sort_run(void){
    int cnt = 0;
    cnt += test_comb();
    return cnt;
}