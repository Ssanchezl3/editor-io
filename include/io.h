#ifndef IO_H
#define IO_H

#include <stddef.h>

#define PAGE_SIZE 4096

int write_file_optimized(
    const char *filename,
    const unsigned char *data,
    size_t size
);

int read_file(
    const char *filename,
    unsigned char **buffer,
    size_t *size
);

#endif