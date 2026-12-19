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

static void merge(vector_t *v, publication_t *buf, size_t left, size_t mid, size_t right, comparator_t cmp, bool desc){
    size_t i = left, j = mid, k = 0;
    while(i<mid&&j<right){
        if(compare(cmp, desc, vector_get(v, j), vector_get(v, i))<0)
            buf[k++] = *vector_get(v, j++);
        else
            buf[k++] = *vector_get(v, i++);
    }
    while(i<mid)
        buf[k++] = *vector_get(v, i++);
    while(j<right)
        buf[k++] = *vector_get(v, j++);
    for(i=0;i<k;i++)
        *vector_get(v, left+i) = buf[i];
}

static void merge_range(vector_t *v, publication_t *buf, size_t left, size_t right, comparator_t cmp, bool desc){
    size_t mid;
    if(right - left < MERGE_PARTS)
        return;
    mid = left + (right - left) / MERGE_PARTS;
    merge_range(v, buf, left, mid, cmp, desc);
    merge_range(v, buf, mid, right, cmp, desc);
    merge(v, buf, left, mid, right, cmp, desc);
}

int sort_merge(vector_t *v, comparator_t cmp, bool desc){
    publication_t *buf;
    size_t n;
    n = vector_size(v);
    if(n<MERGE_PARTS)
        return 0;
    buf = malloc(n * sizeof(*buf));
    if(!buf){
        fprintf(stderr, "out of memory\n");
        return 1;
    }
    merge_range(v, buf, 0, n, cmp, desc);
    free(buf);
    return 0;
}