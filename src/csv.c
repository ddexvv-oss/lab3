#include <stdio.h>
#include <string.h>
#include "csv.h"

#define STR(x) #x
#define TO_STRING(x) STR(x)
#define CSV_FORMAT "%" TO_STRING(TITLE_LEN) "[^,],%" TO_STRING(SURNAME_LEN) "[^,],%" TO_STRING(INITIALS_LEN) "[^,],%" TO_STRING(JOURNAL_LEN) "[^,],%d,%d,%" TO_STRING(RINC_TEXT_LEN) "[^,],%d,%d%n"

static bool is_valid(publication_t *p){
    if(p->year<YEAR_MIN||p->year>YEAR_MAX)
        return false;
    return p->volume>=VOLUME_MIN&&p->pages>=PAGES_MIN&&p->citations>=CITATIONS_MIN;
}

int csv_parse_line(char *line, publication_t *p){
    char rinc[RINC_TEXT_SIZE];
    int len = 0;
    if(sscanf(line, CSV_FORMAT, p->title, p->author_surname, p->author_initials, p->journal, &p->year, &p->volume, rinc, &p->pages, &p->citations, &len)!=CSV_FIELDS)
        return 1;
    if(line[len]&&line[len]!='\n'&&line[len]!='\r')
        return 1;
    if(!strcmp(rinc, RINC_YES))
        p->in_rinc = true;
    else if(!strcmp(rinc, RINC_NO))
        p->in_rinc = false;
    else
        return 1;
    if(!is_valid(p))
        return 1;
    return 0;
}

void csv_write_line(FILE *f, publication_t *p){
    fprintf(f, "%s,%s,%s,%s,%d,%d,%s,%d,%d\n", p->title, p->author_surname, p->author_initials, p->journal,
            p->year, p->volume, p->in_rinc ? RINC_YES : RINC_NO, p->pages, p->citations);
}

int csv_read(FILE *f, vector_t *v, size_t *line_num){
    char line[CSV_LINE_SIZE];
    publication_t p;
    *line_num = 0;
    while(fgets(line, sizeof(line), f)){
        (*line_num)++;
        if(!strchr(line, '\n')&&!feof(f))
            return 1;
        if(line[0]=='\n')
            continue;
        if(csv_parse_line(line, &p)||vector_push_back(v, &p))
            return 1;
    }
    return 0;
}

int csv_write(FILE *f, vector_t *v){
    size_t i;
    for(i=0;i<vector_size(v);i++)
        csv_write_line(f, vector_get(v, i));
    if(ferror(f))
        return 1;
    return 0;
}