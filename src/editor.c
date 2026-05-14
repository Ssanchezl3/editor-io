#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "editor.h"
#include "gap_buffer.h"
#include "compression.h"
#include "crypto.h"
#include "io.h"
#include "format.h"

#define AES_KEY_SIZE 32
#define AES_IV_SIZE 16

void editor_run() {

    GapBuffer *gb = gb_create(1024 * 1024);

    if (!gb) {
        printf("Error creando GapBuffer\n");
        return;
    }

    printf("Ingrese texto (CTRL+D para terminar):\n");

    char temp[PAGE_SIZE];

    ssize_t bytes;

    while ((bytes = read(STDIN_FILENO, temp, PAGE_SIZE)) > 0) {

        for (ssize_t i = 0; i < bytes; i++) {
            gb_insert(gb, temp[i]);
        }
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

    char password[64];

    printf("Ingrese clave AES-256: ");

    fgets(password, sizeof(password), stdin);

    password[strcspn(password, "\n")] = 0;

    unsigned char key[AES_KEY_SIZE];

    unsigned char iv[AES_IV_SIZE] = {0};

    memset(key, 0, AES_KEY_SIZE);

    strncpy((char *)key, password, AES_KEY_SIZE);

    unsigned char *encrypted = NULL;

    int encrypted_size = 0;

    if (encrypt_buffer(
        compressed,
        compressed_size,
        key,
        iv,
        &encrypted,
        &encrypted_size
    ) != 0) {

        printf("Error encriptando\n");

        secure_zero(key, AES_KEY_SIZE);

        secure_zero(password, sizeof(password));

        free(compressed);

        free(text);

        gb_destroy(gb);

        return;
    }

    secure_zero(key, AES_KEY_SIZE);

    secure_zero(password, sizeof(password));

    FileHeader header;

    header.magic = MAGIC_NUMBER;

    header.original_size = original_size;

    header.compressed_size = compressed_size;

    header.encrypted_size = encrypted_size;

    size_t total_size =
        sizeof(FileHeader) + encrypted_size;

    unsigned char *final_buffer =
        malloc(total_size);

    memcpy(
        final_buffer,
        &header,
        sizeof(FileHeader)
    );

    memcpy(
        final_buffer + sizeof(FileHeader),
        encrypted,
        encrypted_size
    );

    if (write_file_optimized(
        "secure_output.bin",
        final_buffer,
        total_size
    ) == 0) {

        printf("Archivo cifrado guardado correctamente\n");

    } else {

        printf("Error escribiendo archivo\n");
    }

    free(final_buffer);

    free(encrypted);

    free(compressed);

    free(text);

    gb_destroy(gb);
}