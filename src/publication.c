#include <string.h>
#include "publication.h"

static int compare_int(int first_value, int second_value)
{
    return (first_value > second_value) - (first_value < second_value);
}

int publication_cmp_year(publication_t *first, publication_t *second)
{
    return compare_int(first->year, second->year);
}

int publication_cmp_author(publication_t *first, publication_t *second)
{
    int result = strcmp(first->author_surname, second->author_surname);
    if (result != 0){
        return result;
    }
    return strcmp(first->author_initials, second->author_initials);
}

int publication_cmp_title(publication_t *first, publication_t *second)
{
    return strcmp(first->title, second->title);
}

int publication_cmp_citations(publication_t *first, publication_t *second)
{
    return compare_int(first->citations, second->citations);
}