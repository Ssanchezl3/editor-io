#include <openssl/evp.h>
#include <openssl/crypto.h>

#include <stdlib.h>
#include <string.h>

#include "crypto.h"

int encrypt_buffer(
    const unsigned char *plaintext,
    int plaintext_len,
    const unsigned char *key,
    const unsigned char *iv,
    unsigned char **ciphertext,
    int *ciphertext_len
) {

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();

    if (!ctx)
        return -1;

    *ciphertext = malloc(plaintext_len + 32);

    if (!*ciphertext) {
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    int len = 0;

    int total_len = 0;

    EVP_EncryptInit_ex(
        ctx,
        EVP_aes_256_cbc(),
        NULL,
        key,
        iv
    );

    EVP_EncryptUpdate(
        ctx,
        *ciphertext,
        &len,
        plaintext,
        plaintext_len
    );

    total_len += len;

    EVP_EncryptFinal_ex(
        ctx,
        *ciphertext + total_len,
        &len
    );

    total_len += len;

    *ciphertext_len = total_len;

    EVP_CIPHER_CTX_free(ctx);

    return 0;
}

int decrypt_buffer(
    const unsigned char *ciphertext,
    int ciphertext_len,
    const unsigned char *key,
    const unsigned char *iv,
    unsigned char **plaintext,
    int *plaintext_len
) {

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();

    if (!ctx)
        return -1;

    *plaintext = malloc(ciphertext_len + 1);

    if (!*plaintext) {
        EVP_CIPHER_CTX_free(ctx);
        return -1;
    }

    int len = 0;

    int total_len = 0;

    EVP_DecryptInit_ex(
        ctx,
        EVP_aes_256_cbc(),
        NULL,
        key,
        iv
    );

    EVP_DecryptUpdate(
        ctx,
        *plaintext,
        &len,
        ciphertext,
        ciphertext_len
    );

    total_len += len;

    EVP_DecryptFinal_ex(
        ctx,
        *plaintext + total_len,
        &len
    );

    total_len += len;

    (*plaintext)[total_len] = '\0';

    *plaintext_len = total_len;

    EVP_CIPHER_CTX_free(ctx);

    return 0;
}

void secure_zero(void *ptr, size_t len) {
    OPENSSL_cleanse(ptr, len);
}