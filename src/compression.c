#include <stdlib.h>
#include <string.h>
#include <zlib.h>
#include "compression.h"

int compress_buffer(
    const unsigned char *input,
    size_t input_size,
    unsigned char **output,
    size_t *output_size
) {
    uLongf bound = compressBound(input_size);

    *output = malloc(bound);

    if (!*output)
        return -1;

    if (compress(*output, &bound, input, input_size) != Z_OK) {
        free(*output);
        return -1;
    }

    *output_size = bound;

    return 0;
}

int decompress_buffer(
    const unsigned char *input,
    size_t input_size,
    unsigned char **output,
    size_t original_size
) {
    *output = malloc(original_size + 1);

    if (!*output)
        return -1;

    uLongf size = original_size;

    if (uncompress(*output, &size, input, input_size) != Z_OK) {
        free(*output);
        return -1;
    }

    (*output)[size] = '\0';

    return 0;
}