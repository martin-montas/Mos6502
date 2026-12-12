#include "vector.h"

void initArray(Array* a) {
    a->array = NULL;
    a->used  = 0;
    a->size  = 0;
}

void insertArray(Array* a, int element) {
    if (a->used == a->size) {
        size_t newSize = a->size == 0 ? 1 : a->size * 2;

        int* tmp = realloc(a->array, newSize * sizeof(int));

        if (tmp == NULL) {
            return;
        }

        a->array = tmp;
        a->size  = newSize;
    }

    a->array[a->used++] = element;
}

void freeArray(Array* a) {
    free(a->array);
    a->array = NULL;
    a->used = a->size = 0;
}
