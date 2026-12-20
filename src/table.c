#include "table.h"

static void print_border(FILE *f){
    int i;
    for(i=0;i<TABLE_WIDTH;i++)
        fputc('-', f);
    fputc('\n', f);
}

void table_print(FILE *f, vector_t *v){
    size_t i;
    publication_t *p;
    print_border(f);
    fprintf(f, "|%-*s|%-*s|%-*s|%-*s|%*s|%*s|%-*s|%*s|%*s|\n",
            TABLE_TITLE_WIDTH, "Title", TABLE_SURNAME_WIDTH, "Author", TABLE_INITIALS_WIDTH, "Init.",
            TABLE_JOURNAL_WIDTH, "Journal", TABLE_NUMBER_WIDTH, "Year", TABLE_NUMBER_WIDTH, "Vol.",
            TABLE_RINC_WIDTH, "RINC", TABLE_NUMBER_WIDTH, "Pages", TABLE_NUMBER_WIDTH, "Cit.");
    print_border(f);
    for(i=0;i<vector_size(v);i++){
        p = vector_get(v, i);
        fprintf(f, "|%-*.*s|%-*.*s|%-*.*s|%-*.*s|%*d|%*d|%-*s|%*d|%*d|\n",
                TABLE_TITLE_WIDTH, TABLE_TITLE_WIDTH, p->title,
                TABLE_SURNAME_WIDTH, TABLE_SURNAME_WIDTH, p->author_surname,
                TABLE_INITIALS_WIDTH, TABLE_INITIALS_WIDTH, p->author_initials,
                TABLE_JOURNAL_WIDTH, TABLE_JOURNAL_WIDTH, p->journal,
                TABLE_NUMBER_WIDTH, p->year, TABLE_NUMBER_WIDTH, p->volume,
                TABLE_RINC_WIDTH, p->in_rinc ? RINC_YES : RINC_NO,
                TABLE_NUMBER_WIDTH, p->pages, TABLE_NUMBER_WIDTH, p->citations);
    }
    print_border(f);
}