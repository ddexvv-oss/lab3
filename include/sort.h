#pragma once

#include <stdbool.h>
#include "vector.h"

void sort_comb(vector_t *v, comparator_t cmp, bool desc);
int sort_merge(vector_t *v, comparator_t cmp, bool desc);
