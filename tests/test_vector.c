#include <stdlib.h>
#include "test.h"
#include "vector.h"

#define MANY_ITEMS 100

static publication_t make_item(int year){
    publication_t p = {.title = "T", .author_surname = "S", .author_initials = "A.A.", .journal = "J",
                       .year = year, .volume = 1, .in_rinc = true, .pages = 1, .citations = 0};
    return p;
}

static vector_t *make_vector(int *years, int count){
    vector_t *v;
    publication_t p;
    int i;
    if(vector_create(&v))
        return NULL;
    for(i=0;i<count;i++){
        p = make_item(years[i]);
        if(vector_push_back(v, &p)){
            vector_destroy(v);
            return NULL;
        }
    }
    return v;
}

static bool has_years(vector_t *v, int *years, int count){
    int i;
    if(vector_size(v)!=count)
        return false;
    for(i=0;i<count;i++)
        if(vector_get(v, i)->year!=years[i])
            return false;
    return true;
}

static int test_create(void){
    vector_t *v;
    CHECK(!vector_create(&v));
    CHECK(vector_size(v)==0);
    CHECK(!vector_get(v, 0));
    CHECK(vector_begin(v)==vector_end(v));
    vector_destroy(v);
    vector_destroy(NULL);
    return 0;
}

static int test_push_back_get(void){
    int years[] = {2001, 2002, 2003};
    vector_t *v;
    v = make_vector(years, COUNT_OF(years));
    CHECK(v);
    CHECK(has_years(v, years, COUNT_OF(years)));
    CHECK(!vector_get(v, 3));
    CHECK(!vector_get(v, -1));
    vector_destroy(v);
    return 0;
}

static int test_push_front_insert(void){
    int years[] = {2002, 2004};
    int expected[] = {2001, 2002, 2003, 2004, 2005};
    vector_t *v;
    publication_t p;
    v = make_vector(years, COUNT_OF(years));
    CHECK(v);
    p = make_item(2001);
    CHECK(!vector_push_front(v, &p));
    p = make_item(2003);
    CHECK(!vector_insert(v, 2, &p));
    p = make_item(2005);
    CHECK(!vector_insert(v, 4, &p));
    CHECK(has_years(v, expected, COUNT_OF(expected)));
    CHECK(vector_insert(v, 7, &p)==1);
    CHECK(vector_size(v)==5);
    vector_destroy(v);
    return 0;
}

static int test_erase_pop(void){
    int years[] = {2001, 2002, 2003, 2004, 2005};
    int after_erase[] = {2001, 2002, 2004, 2005};
    int after_pops[] = {2002, 2004};
    vector_t *v;
    publication_t tmp;
    v = make_vector(years, COUNT_OF(years));
    CHECK(v);
    CHECK(!vector_erase(v, 2, &tmp));
    CHECK(tmp.year==2003);
    CHECK(has_years(v, after_erase, COUNT_OF(after_erase)));
    CHECK(!vector_pop_front(v, &tmp));
    CHECK(tmp.year==2001);
    CHECK(!vector_pop_back(v, &tmp));
    CHECK(tmp.year==2005);
    CHECK(has_years(v, after_pops, COUNT_OF(after_pops)));
    CHECK(vector_erase(v, 2, NULL)==1);
    CHECK(!vector_pop_back(v, NULL));
    CHECK(!vector_pop_front(v, NULL));
    CHECK(vector_size(v)==0);
    CHECK(vector_pop_back(v, NULL)==1);
    CHECK(vector_pop_front(v, NULL)==1);
    vector_destroy(v);
    return 0;
}

static int test_swap(void){
    int years[] = {2001, 2002, 2003};
    int expected[] = {2003, 2002, 2001};
    vector_t *v;
    v = make_vector(years, COUNT_OF(years));
    CHECK(v);
    CHECK(!vector_swap(v, 0, 2));
    CHECK(has_years(v, expected, COUNT_OF(expected)));
    CHECK(!vector_swap(v, 1, 1));
    CHECK(has_years(v, expected, COUNT_OF(expected)));
    CHECK(vector_swap(v, 0, 3)==1);
    vector_destroy(v);
    return 0;
}

static int test_iterators(void){
    int years[] = {2001, 2002, 2003};
    vector_t *v;
    publication_t *it;
    int cnt = 0;
    v = make_vector(years, COUNT_OF(years));
    CHECK(v);
    for(it=vector_begin(v);it!=vector_end(v);it=vector_next(v, it)){
        CHECK(it->year==years[cnt]);
        cnt++;
    }
    CHECK(cnt==3);
    it = vector_end(v);
    while((it = vector_prev(v, it))){
        cnt--;
        CHECK(it->year==years[cnt]);
    }
    CHECK(cnt==0);
    CHECK(!vector_next(v, vector_end(v)));
    CHECK(!vector_prev(v, vector_begin(v)));
    vector_destroy(v);
    return 0;
}

static int test_growth(void){
    vector_t *v;
    publication_t p;
    int i;
    CHECK(!vector_create(&v));
    for(i=0;i<MANY_ITEMS;i++){
        p = make_item(i);
        CHECK(!vector_push_back(v, &p));
    }
    CHECK(vector_size(v)==MANY_ITEMS);
    for(i=0;i<MANY_ITEMS;i++)
        CHECK(vector_get(v, i)->year==i);
    vector_destroy(v);
    return 0;
}

static int test_insert_own_element(void){
    vector_t *v;
    publication_t p;
    int i;
    p = make_item(1999);
    CHECK(!vector_create(&v));
    CHECK(!vector_push_back(v, &p));
    for(i=0;i<MANY_ITEMS;i++)
        CHECK(!vector_push_back(v, vector_get(v, 0)));
    for(i=0;i<=MANY_ITEMS;i++)
        CHECK(vector_get(v, i)->year==1999);
    vector_destroy(v);
    return 0;
}

static int test_array_conversion(void){
    publication_t arr[] = {make_item(2001), make_item(2002), make_item(2003)};
    int years[] = {2001, 2002, 2003};
    vector_t *v;
    publication_t *p;
    int cnt;
    CHECK(!vector_create(&v));
    CHECK(!vector_from_array(v, arr, COUNT_OF(arr)));
    CHECK(has_years(v, years, COUNT_OF(years)));
    CHECK(!vector_to_array(v, &p, &cnt));
    CHECK(cnt==3);
    CHECK(p[0].year==2001&&p[2].year==2003);
    p[0].year = 1;
    CHECK(vector_get(v, 0)->year==2001);
    free(p);
    vector_clear(v);
    CHECK(!vector_to_array(v, &p, &cnt));
    CHECK(!p&&cnt==0);
    vector_destroy(v);
    return 0;
}

static int test_clear(void){
    int years[] = {2001, 2002};
    vector_t *v;
    publication_t p;
    p = make_item(2010);
    v = make_vector(years, COUNT_OF(years));
    CHECK(v);
    vector_clear(v);
    CHECK(vector_size(v)==0);
    CHECK(vector_begin(v)==vector_end(v));
    CHECK(!vector_push_back(v, &p));
    CHECK(vector_get(v, 0)->year==2010);
    vector_destroy(v);
    return 0;
}

int test_vector_run(void){
    int cnt = 0;
    cnt += test_create();
    cnt += test_push_back_get();
    cnt += test_push_front_insert();
    cnt += test_erase_pop();
    cnt += test_swap();
    cnt += test_iterators();
    cnt += test_growth();
    cnt += test_insert_own_element();
    cnt += test_array_conversion();
    cnt += test_clear();
    return cnt;
}