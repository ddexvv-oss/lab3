#include <string.h>
#include "publication.h"

static int compare_int(int first, int second){
    if(first<second)
        return -1;
    if(first>second)
        return 1;
    return 0;
}

int publication_cmp_year(publication_t *first, publication_t *second){
    return compare_int(first->year, second->year);
}

int publication_cmp_author(publication_t *first, publication_t *second){
    int res;
    res = strcmp(first->author_surname, second->author_surname);
    if(res)
        return res;
    return strcmp(first->author_initials, second->author_initials);
}

int publication_cmp_title(publication_t *first, publication_t *second){
    return strcmp(first->title, second->title);
}

int publication_cmp_citations(publication_t *first, publication_t *second){
    return compare_int(first->citations, second->citations);
}