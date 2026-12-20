#pragma once
#include <stdbool.h>
#include <stddef.h>

typedef enum{
    MODE_NONE,
    MODE_GENERATE,
    MODE_SORT,
    MODE_PRINT
} run_mode_t;

typedef struct Options{
    run_mode_t mode;
    size_t count;
    char *in;
    char *out;
    bool desc;
    bool comb;
} options_t;

int args_parse(int argc, char **argv, options_t *opt);