#pragma once
#include <stdio.h>
#include "publication.h"
#include "vector.h"

int csv_parse_line(char *line, publication_t *p);
void csv_write_line(FILE *f, publication_t *p);
int csv_read(FILE *f, vector_t *v, size_t *line_num);
int csv_write(FILE *f, vector_t *v);