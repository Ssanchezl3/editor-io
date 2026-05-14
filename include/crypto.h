#ifndef CRYPTO_H
#define CRYPTO_H

#include <stddef.h>

int encrypt_buffer(
    const unsigned char *plaintext,
    int plaintext_len,
    const unsigned char *key,
    const unsigned char *iv,
    unsigned char **ciphertext,
    int *ciphertext_len
);

int decrypt_buffer(
    const unsigned char *ciphertext,
    int ciphertext_len,
    const unsigned char *key,
    const unsigned char *iv,
    unsigned char **plaintext,
    int *plaintext_len
);

void secure_zero(void *ptr, size_t len);

#endif