#include <stdlib.h>
#include <string.h>
#include "test.h"
#include "csv.h"
#include "generator.h"

#define CSV_TEST_COUNT 50

static int test_parse_line(void){
    publication_t p;
    size_t i;
    char *bad[] = {
        "",
        "Fusion,Ivanov,I.I.,Atomic Energy,2020,5,YES,10",
        "Fusion,,I.I.,Atomic Energy,2020,5,YES,10,3",
        "Fusion,Ivanov,I.I.,Atomic Energy,99,5,YES,10,3",
        "Fusion,Ivanov,I.I.,Atomic Energy,2020,5,MAYBE,10,3",
        "Fusion,Ivanov,I.I.,Atomic Energy,2020,5,YES,10,3,7"
    };
    CHECK(!csv_parse_line("Fusion,Ivanov,I.I.,Atomic Energy,2020,5,YES,10,3\n", &p));
    CHECK(!strcmp(p.title, "Fusion")&&!strcmp(p.author_surname, "Ivanov"));
    CHECK(!strcmp(p.author_initials, "I.I.")&&!strcmp(p.journal, "Atomic Energy"));
    CHECK(p.year==2020&&p.volume==5&&p.in_rinc&&p.pages==10&&p.citations==3);
    for(i=0;i<COUNT_OF(bad);i++)
        CHECK(csv_parse_line(bad[i], &p));
    return 0;
}

static int test_write_line(void){
    publication_t p = {"Fusion", "Ivanov", "I.I.", "Atomic Energy", 2020, 5, true, 10, 3};
    char line[CSV_LINE_SIZE];
    FILE *f;
    f = fopen(TEST_TMP_FILE, "w+");
    CHECK(f);
    csv_write_line(f, &p);
    rewind(f);
    CHECK(fgets(line, sizeof(line), f));
    fclose(f);
    remove(TEST_TMP_FILE);
    CHECK(!strcmp(line, "Fusion,Ivanov,I.I.,Atomic Energy,2020,5,YES,10,3\n"));
    return 0;
}

static bool is_same(publication_t *first, publication_t *second){
    if(strcmp(first->title, second->title)||strcmp(first->author_surname, second->author_surname))
        return false;
    if(strcmp(first->author_initials, second->author_initials)||strcmp(first->journal, second->journal))
        return false;
    if(first->year!=second->year||first->volume!=second->volume||first->in_rinc!=second->in_rinc)
        return false;
    return first->pages==second->pages&&first->citations==second->citations;
}

static int test_read_write(void){
    vector_t *src, *dst;
    FILE *f;
    size_t line_num, i;
    CHECK(!vector_create(&src));
    CHECK(!vector_create(&dst));
    srand(TEST_SEED);
    CHECK(!generator_generate(src, CSV_TEST_COUNT));
    f = fopen(TEST_TMP_FILE, "w+");
    CHECK(f);
    CHECK(!csv_write(f, src));
    rewind(f);
    CHECK(!csv_read(f, dst, &line_num));
    CHECK(vector_size(dst)==CSV_TEST_COUNT);
    for(i=0;i<CSV_TEST_COUNT;i++)
        CHECK(is_same(vector_get(src, i), vector_get(dst, i)));
    fclose(f);
    f = fopen(TEST_TMP_FILE, "w+");
    CHECK(f);
    fputs("Fusion,Ivanov,I.I.,Atomic Energy,2020,5,YES,10,3\nbad line\n", f);
    rewind(f);
    CHECK(csv_read(f, dst, &line_num));
    CHECK(line_num==2);
    fclose(f);
    remove(TEST_TMP_FILE);
    vector_destroy(src);
    vector_destroy(dst);
    return 0;
}

int test_csv_run(void){
    int cnt = 0;
    cnt += test_parse_line();
    cnt += test_write_line();
    cnt += test_read_write();
    return cnt;
}