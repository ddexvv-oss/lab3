#pragma once

#include <stdio.h>

#define CHECK(condition) if (!(condition)) { fprintf(stderr, "  FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); return 1; }

int test_publication_run(void);