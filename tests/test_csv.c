#include <string.h>
#include "test.h"
#include "csv.h"

static int test_parse_line(void){
    publication_t p;
    size_t i;
    char *bad[] ={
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

int test_csv_run(void){
    int cnt = 0;
    cnt += test_parse_line();
    return cnt;
}