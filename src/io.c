#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "io.h"

int write_file_optimized(
    const char *filename,
    const unsigned char *data,
    size_t size
) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd < 0)
        return -1;

    size_t written = 0;

    while (written < size) {
        size_t chunk = PAGE_SIZE;

        if (size - written < PAGE_SIZE)
            chunk = size - written;

        ssize_t result = write(fd, data + written, chunk);

        if (result < 0) {
            close(fd);
            return -1;
        }

        written += result;
    }

    close(fd);

    return 0;
}

int read_file(
    const char *filename,
    unsigned char **buffer,
    size_t *size
) {
    int fd = open(filename, O_RDONLY);

    if (fd < 0)
        return -1;

    struct stat st;

    fstat(fd, &st);

    *size = st.st_size;

    *buffer = malloc(*size);

    if (!*buffer) {
        close(fd);
        return -1;
    }

    read(fd, *buffer, *size);

    close(fd);

    return 0;
}