// Referensi super: https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.180-4.pdf

#ifndef HASHSHA256_H
#define HASHSHA256_H
#include "adt/boolean.h"
#include "utils/string/string.h"
#include <stdlib.h>

#define byteSwap32(x)                          \
    (((x) >> 24) | (((x) & 0x00FF0000) >> 8) | \
     (((x) & 0x0000FF00) << 8) | ((x) << 24))
#define byteSwap64(x)                                                          \
    ((((x) >> 56) & 0x00000000000000FF) | (((x) >> 40) & 0x000000000000FF00) | \
     (((x) >> 24) & 0x0000000000FF0000) | (((x) >> 8) & 0x00000000FF000000) |  \
     (((x) << 8) & 0x000000FF00000000) | (((x) << 24) & 0x0000FF0000000000) |  \
     (((x) << 40) & 0x00FF000000000000) | (((x) << 56) & 0xFF00000000000000))

// Union biar bisa gonta-ganti tipe data
typedef union Block {
    char u8[64];               // char
    unsigned int u32[16];      // unsigned int
    unsigned long long u64[8]; // unsigned long long
} Block;

// Hasil hash
typedef struct Hash {
    char hex[65];
} Hash;

// Status menge-hash
typedef enum Status {
    READ,
    PAD0,
    PAD1,
    FINISH
} Status;

// Cek apakah mesin ini pake endian
boolean endianCheck();

// Magic function :>
unsigned int sig0(unsigned int x);

// Magic function :>
unsigned int sig1(unsigned int x);

// Magic function :>
unsigned int SIG0(unsigned int x);

// Magic function :>
unsigned int SIG1(unsigned int x);

// Untuk setiap bit: if x then y else z
unsigned int chooseBit(unsigned int x, unsigned int y, unsigned int z);

// Untuk setiap bit: if jumlah bit 1 > jumlah bit 2 then 1 else 0
unsigned int majorBit(unsigned int x, unsigned int y, unsigned int z);

// Shift bit ke kanan
unsigned int shiftRight(unsigned int x, unsigned int a);

// Shift bit ke kanan, tapi yang di-shift jadi di kiri
unsigned int rotateRight(unsigned int x, unsigned int a);

unsigned int convertToHex(unsigned int c);

boolean fillBlock(char **str, Block *block, Status *state, unsigned long long *numBits);

/**
 * Hash sha256
 * Tapi
 */
Hash calculateHash(char *str);

#endif