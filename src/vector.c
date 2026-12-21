#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "vector.h"

struct Vector{
    publication_t *data;
    int size;
    int capacity;
};

static int vector_reserve(vector_t *v, int needed){
    int cap;
    publication_t *tmp;
    cap = v->capacity;
    if(needed<=cap)
        return 0;
    while(cap<needed){
        if(cap>INT_MAX/VECTOR_GROWTH_FACTOR)
            return 1;
        cap = cap * VECTOR_GROWTH_FACTOR;
    }
    if(cap>INT_MAX/(int)sizeof(publication_t))
        return 1;
    tmp = realloc(v->data, cap * sizeof(publication_t));
    if(!tmp)
        return 1;
    v->data = tmp;
    v->capacity = cap;
    return 0;
}

int vector_create(vector_t **out){
    vector_t *v;
    v = malloc(sizeof(vector_t));
    if(!v)
        return 1;
    v->data = malloc(VECTOR_INITIAL_CAPACITY * sizeof(publication_t));
    if(!v->data){
        free(v);
        return 1;
    }
    v->size = 0;
    v->capacity = VECTOR_INITIAL_CAPACITY;
    *out = v;
    return 0;
}

void vector_destroy(vector_t *v){
    if(!v)
        return;
    free(v->data);
    free(v);
}

int vector_size(vector_t *v){
    return v->size;
}

publication_t *vector_get(vector_t *v, int index){
    if(index>=v->size || index<0)
        return NULL;
    return &v->data[index];
}

publication_t *vector_begin(vector_t *v){
    return v->data;
}

publication_t *vector_end(vector_t *v){
    return v->data + v->size;
}

publication_t *vector_next(vector_t *v, publication_t *it){
    if(!it||it<v->data||it>=v->data+v->size)
        return NULL;
    return it + 1;
}

publication_t *vector_prev(vector_t *v, publication_t *it){
    if(!it||it<=v->data||it>v->data+v->size)
        return NULL;
    return it - 1;
}

int vector_insert(vector_t *v, int index, publication_t *item){
    publication_t tmp;
    if(index>v->size||v->size==INT_MAX||index<0)
        return 1;
    tmp = *item;
    if(vector_reserve(v, v->size + 1))
        return 1;
    memmove(&v->data[index+1], &v->data[index], (v->size - index) * sizeof(publication_t));
    v->data[index] = tmp;
    v->size++;
    return 0;
}

int vector_push_front(vector_t *v, publication_t *item){
    return vector_insert(v, 0, item);
}

int vector_push_back(vector_t *v, publication_t *item){
    return vector_insert(v, v->size, item);
}

int vector_erase(vector_t *v, int index, publication_t *out){
    if(index>=v->size||index<0)
        return 1;
    if(out)
        *out = v->data[index];
    memmove(&v->data[index], &v->data[index+1], (v->size - index - 1) * sizeof(publication_t));
    v->size--;
    return 0;
}

int vector_pop_front(vector_t *v, publication_t *out){
    return vector_erase(v, 0, out);
}

int vector_pop_back(vector_t *v, publication_t *out){
    if(v->size==0)
        return 1;
    return vector_erase(v, v->size - 1, out);
}

int vector_swap(vector_t *v, int i, int j){
    publication_t tmp;
    if(i>=v->size||j>=v->size||i<0||j<0)
        return 1;
    tmp = v->data[i];
    v->data[i] = v->data[j];
    v->data[j] = tmp;
    return 0;
}

int vector_from_array(vector_t *v, publication_t *array, int count){
    if(count<0)
        return 1;
    if(vector_reserve(v, count))
        return 1;
    if(count>0)
        memcpy(v->data, array, count * sizeof(publication_t));
    v->size = count;
    return 0;
}

int vector_to_array(vector_t *v, publication_t **out_array, int *out_count){
    publication_t *p;
    *out_array = NULL;
    *out_count = v->size;
    if(v->size==0)
        return 0;
    p = malloc(v->size * sizeof(publication_t));
    if(!p)
        return 1;
    memcpy(p, v->data, v->size * sizeof(publication_t));
    *out_array = p;
    return 0;
}

void vector_clear(vector_t *v){
    v->size = 0;
}