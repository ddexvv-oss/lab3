#include <stdlib.h>
#include <string.h>
#include "test.h"
#include "generator.h"

#define GENERATED_COUNT 500

static bool is_valid(publication_t *p){
    if(!strlen(p->title) || !strlen(p->author_surname) || !strlen(p->journal))
        return false;
    if(strlen(p->author_initials)!=strlen("A.B.") || !strchr(p->author_initials, '.'))
        return false;
    if(strchr(p->title, ',')||strchr(p->journal, ','))
        return false;
    if(p->year<GEN_YEAR_MIN||p->year>GEN_YEAR_MAX)
        return false;
    if(p->volume<GEN_VOLUME_MIN||p->volume>GEN_VOLUME_MAX)
        return false;
    if(p->pages<GEN_PAGES_MIN||p->pages>GEN_PAGES_MAX)
        return false;
    return p->citations>=GEN_CITATIONS_MIN&&p->citations<=GEN_CITATIONS_MAX;
}

static int test_fill(void){
    publication_t p;
    int i;
    int cnt = 0;
    srand(TEST_SEED);
    for (i=0; i<GENERATED_COUNT; i++){
        generator_fill(&p);
        CHECK(is_valid(&p));
        cnt += p.in_rinc;

    }

    CHECK(cnt>0&&cnt<GENERATED_COUNT);
    return 0;
}

static int test_generate(void){
    vector_t *v;
    size_t i;
    CHECK(!vector_create(&v));
    srand(TEST_SEED);
    CHECK(!generator_generate(v, GENERATED_COUNT));
    CHECK(vector_size(v)==GENERATED_COUNT);
    for(i=0;i<vector_size(v);i++)
        CHECK(is_valid(vector_get(v, i)));
    CHECK(!generator_generate(v, 0));
    CHECK(vector_size(v)==GENERATED_COUNT);
    vector_destroy(v);
    return 0;
}


int test_generator_run(void){
    int cnt=0;
    cnt += test_fill();
    cnt += test_generate();
    return cnt;
}














