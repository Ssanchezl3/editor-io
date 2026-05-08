#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "editor.h"
#include "gap_buffer.h"
#include "compression.h"
#include "io.h"
#include "format.h"

void editor_run() {
    GapBuffer *gb = gb_create(1024 * 1024);

    if (!gb) {
        printf("Error creando GapBuffer\n");
        return;
    }

    printf("Ingrese texto (ENTER + CTRL+D para terminar):\n");

    int c;

    while ((c = getchar()) != EOF) {
        gb_insert(gb, (char)c);
    }

    size_t original_size;

    char *text = gb_export(gb, &original_size);

    unsigned char *compressed = NULL;
    size_t compressed_size = 0;

    if (compress_buffer(
        (unsigned char *)text,
        original_size,
        &compressed,
        &compressed_size
    ) != 0) {
        printf("Error comprimiendo\n");
        free(text);
        gb_destroy(gb);
        return;
    }

    FileHeader header;

    header.magic = MAGIC_NUMBER;
    header.original_size = original_size;
    header.compressed_size = compressed_size;

    size_t total_size = sizeof(FileHeader) + compressed_size;

    unsigned char *final_buffer = malloc(total_size);

    memcpy(final_buffer, &header, sizeof(FileHeader));

    memcpy(
        final_buffer + sizeof(FileHeader),
        compressed,
        compressed_size
    );

    if (write_file_optimized(
        "output.bin",
        final_buffer,
        total_size
    ) == 0) {
        printf("Archivo guardado correctamente\n");
    } else {
        printf("Error escribiendo archivo\n");
    }

    free(final_buffer);
    free(compressed);
    free(text);
    gb_destroy(gb);
}