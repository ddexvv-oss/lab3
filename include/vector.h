#pragma once
#include <stddef.h>
#include "publication.h"

typedef struct Vector vector_t;

int vector_create(vector_t **out);
void vector_destroy(vector_t *v);
size_t vector_size(vector_t *v);
publication_t *vector_get(vector_t *v, size_t index);
publication_t *vector_begin(vector_t *v);
publication_t *vector_end(vector_t *v);
publication_t *vector_next(vector_t *v, publication_t *it);
publication_t *vector_prev(vector_t *v, publication_t *it);
int vector_push_front(vector_t *v, publication_t *item);
int vector_push_back(vector_t *v, publication_t *item);
int vector_insert(vector_t *v, size_t index, publication_t *item);
int vector_pop_front(vector_t *v, publication_t *out);
int vector_pop_back(vector_t *v, publication_t *out);
int vector_erase(vector_t *v, size_t index, publication_t *out);
int vector_swap(vector_t *v, size_t i, size_t j);
int vector_from_array(vector_t *v, publication_t *array, size_t count);
int vector_to_array(vector_t *v, publication_t **out_array, size_t *out_count);
void vector_clear(vector_t *v);