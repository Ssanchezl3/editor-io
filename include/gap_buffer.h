#ifndef GAP_BUFFER_H
#define GAP_BUFFER_H

#include <stddef.h>

typedef struct {
    char *buffer;
    size_t gap_start;
    size_t gap_end;
    size_t capacity;
} GapBuffer;

GapBuffer *gb_create(size_t capacity);
void gb_insert(GapBuffer *gb, char c);
void gb_destroy(GapBuffer *gb);
char *gb_export(GapBuffer *gb, size_t *size);

#endif