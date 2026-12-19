#pragma once
#include "publication.h"
#include <stddef.h>
#include "vector.h"

int generator_generate(vector_t *v, size_t count);
void generator_fill(publication_t *p);