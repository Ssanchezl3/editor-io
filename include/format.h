#ifndef FORMAT_H
#define FORMAT_H

#include <stdint.h>

#define MAGIC_NUMBER 0x45444954

#pragma pack(push, 1)

typedef struct {

    uint32_t magic;

    uint32_t original_size;

    uint32_t compressed_size;

    uint32_t encrypted_size;

} FileHeader;

#pragma pack(pop)

#endif