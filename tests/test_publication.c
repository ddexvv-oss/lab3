#include "test.h"
#include "publication.h"

static int test_cmp_year(void){
    publication_t old_pub = {.year = 2001};
    publication_t new_pub = {.year = 2010};
    publication_t same_pub = {.year = 2001};
    CHECK(publication_cmp_year(&old_pub, &new_pub)<0);
    CHECK(publication_cmp_year(&new_pub, &old_pub)>0);
    CHECK(publication_cmp_year(&old_pub, &same_pub)==0);
    return 0;
}

static int test_cmp_author(void){
    publication_t ivanov_aa = {.author_surname = "Ivanov", .author_initials = "A.A."};
    publication_t petrov_aa = {.author_surname = "Petrov", .author_initials = "A.A."};
    publication_t ivanov_bb = {.author_surname = "Ivanov", .author_initials = "B.B."};
    publication_t ivanov_copy = {.author_surname = "Ivanov", .author_initials = "A.A."};
    CHECK(publication_cmp_author(&ivanov_aa, &petrov_aa)<0);
    CHECK(publication_cmp_author(&petrov_aa, &ivanov_aa)>0);
    CHECK(publication_cmp_author(&ivanov_aa, &ivanov_bb)<0);
    CHECK(publication_cmp_author(&ivanov_aa, &ivanov_copy)==0);
    return 0;
}

static int test_cmp_title(void){
    publication_t analysis = {.title = "Analysis of quantum dots"};
    publication_t stability = {.title = "Stability of fusion reactors"};
    CHECK(publication_cmp_title(&analysis, &stability)<0);
    CHECK(publication_cmp_title(&stability, &analysis)>0);
    CHECK(publication_cmp_title(&analysis, &analysis)==0);
    return 0;
}

static int test_cmp_citations(void){
    publication_t unknown = {.citations = 0};
    publication_t famous = {.citations = 500};
    CHECK(publication_cmp_citations(&unknown, &famous)<0);
    CHECK(publication_cmp_citations(&famous, &unknown)>0);
    CHECK(publication_cmp_citations(&famous, &famous)==0);
    return 0;
}

int test_publication_run(void){
    int cnt = 0;
    cnt += test_cmp_year();
    cnt += test_cmp_author();
    cnt += test_cmp_title();
    cnt += test_cmp_citations();
    return cnt;
}