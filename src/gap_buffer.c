#include <stdlib.h>
#include <string.h>
#include "gap_buffer.h"

GapBuffer *gb_create(size_t capacity) {
    GapBuffer *gb = malloc(sizeof(GapBuffer));

    if (!gb)
        return NULL;

    gb->buffer = calloc(capacity, sizeof(char));

    if (!gb->buffer) {
        free(gb);
        return NULL;
    }

    gb->gap_start = 0;
    gb->gap_end = capacity - 1;
    gb->capacity = capacity;

    return gb;
}

void gb_insert(GapBuffer *gb, char c) {
    if (gb->gap_start >= gb->gap_end)
        return;

    gb->buffer[gb->gap_start++] = c;
}

char *gb_export(GapBuffer *gb, size_t *size) {
    *size = gb->gap_start;

    char *out = malloc(*size + 1);

    memcpy(out, gb->buffer, *size);

    out[*size] = '\0';

    return out;
}

void gb_destroy(GapBuffer *gb) {
    if (!gb)
        return;

    free(gb->buffer);
    free(gb);
}