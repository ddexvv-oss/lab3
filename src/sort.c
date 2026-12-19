#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

static int compare(comparator_t cmp, bool desc, publication_t *first, publication_t *second){
    if(desc)
        return cmp(second, first);
    return cmp(first, second);
}

void sort_comb(vector_t *v, comparator_t cmp, bool desc){
    size_t n, gap, i;
    bool swapped = true;
    n = vector_size(v);
    gap = n;

    while(gap>1 || swapped){
        gap = gap * COMB_SHRINK_NUMERATOR / COMB_SHRINK_DENOMINATOR;
        if(!gap)
            gap = 1;
        swapped = false;
        for (i=0; i+gap<n; i++){
            if(compare(cmp, desc, vector_get(v, i), vector_get(v, i+gap))> 0){
                vector_swap(v, i, i+gap);
                swapped = true;

            }
        }
    }
}

