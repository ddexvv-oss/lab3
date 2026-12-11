#pragma once

#include <stdbool.h>
#include "constants.h"

typedef struct Publication {
    char title[TITLE_SIZE];
    char author_surname[SURNAME_SIZE];
    char author_initials[INITIALS_SIZE];
    char journal[JOURNAL_SIZE];
    int year;
    int volume;
    bool in_rinc;
    int pages;
    int citations;
} publication_t;

typedef int (*comparator_t)(publication_t *first, publication_t *second);

int publication_cmp_year(publication_t *first, publication_t *second);
int publication_cmp_author(publication_t *first, publication_t *second);
int publication_cmp_title(publication_t *first, publication_t *second);
int publication_cmp_citations(publication_t *first, publication_t *second);