#ifndef _VECTOR_H__
#define _VECTOR_H__

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

// Source - https://stackoverflow.com/a/3536261
// Posted by casablanca, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-12, License - CC BY-SA 4.0

typedef struct {
    int*   array;
    size_t used;
    size_t size;
} Array;

void initArray(Array* a, size_t initialSize);
void insertArray(Array* a, int element);
void freeArray(Array* a);

#endif // !_VECTOR_H__
