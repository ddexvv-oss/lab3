#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "generator.h"
#include "constants.h"

#define COUNT_OF(array) (sizeof(array)/sizeof((array)[0]))

static char *title_starts[] = {
    "Analysis of", "Modeling of", "Optimization of", "A review of", "Experimental study of",
    "Numerical simulation of", "New approach to", "Statistical analysis of", "Problems of",
    "Development of"
};

static char *title_topics[] = {
     "fast neutron reactors", "VVER-1200 fuel rods", "tokamak plasma", "radiation shielding",
    "isotope separation", "the nuclear fuel cycle", "neutron flux detectors", "medical radioisotopes",
    "laser fusion targets", "radioactive waste", "dark matter detectors", "heavy ion beams"
};

static char *surnames[] = {
    "Simanovsky", "Samusev", "Bublik", "Abdullin", "LUkmanov", "Popov", "Vasiliev", "Sokolova",
    "Mikhailov", "Novikov", "Jidibaeva", "Morozov", "Putin", "Dubravina", "Buharova", "Semenov"
};

static char *journals[] = {
    "Vestnik MEPhI", "Nuclear Physics and Engineering", "Atomic Energy",
    "Physics of Atomic Nuclei", "Nuclear Energy and Technology", "Plasma Physics Reports",
    "Quantum Electronics"
};

static char letters[] = "ABDEGIKLMNOPSTVY";

static int random_range(int min, int max){
    return min + rand() % (max - min + 1);
}

static char *random_item(char **bank, size_t n){
    return bank[rand() % n];
}

static char random_letter(void){
    return letters[rand() % strlen(letters)];
}

void generator_fill(publication_t *p){
    snprintf(p->title, TITLE_SIZE, "%s %s", random_item(title_starts, COUNT_OF(title_starts)),
             random_item(title_topics, COUNT_OF(title_topics)));
    snprintf(p->author_surname, SURNAME_SIZE, "%s", random_item(surnames, COUNT_OF(surnames)));
    snprintf(p->author_initials, INITIALS_SIZE, "%c.%c.", random_letter(), random_letter());
    snprintf(p->journal, JOURNAL_SIZE, "%s", random_item(journals, COUNT_OF(journals)));
    p->year = random_range(GEN_YEAR_MIN, GEN_YEAR_MAX);
    p->volume = random_range(GEN_VOLUME_MIN, GEN_VOLUME_MAX);
    p->in_rinc = rand() % PERCENT_MAX<GEN_RINC_PERCENT;
    p->pages = random_range(GEN_PAGES_MIN, GEN_PAGES_MAX);
    p->citations = random_range(GEN_CITATIONS_MIN, GEN_CITATIONS_MAX);
}

int generatot_generate(vector_t *v, size_t count){
    publication_t p;
    size_t i;
    for(i=0; i< count; i++){
        generator_fill(&p);
        if(vector_push_back(v, &p));
            return 1;
    }
    return 0;
}
