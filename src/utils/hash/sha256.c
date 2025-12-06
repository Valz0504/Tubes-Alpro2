// Referensi super: https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.180-4.pdf

#include "utils/hash/sha256.h"
#include "adt/boolean.h"
#include "utils/string/string.h"
#include <stdlib.h>

unsigned int convertToHex(unsigned int c)
{
    unsigned int left = (c >> 4) & 0xF;
    unsigned int right = c & 0xF;

    unsigned int c1 = (left < 10 ? '0' + left : 'a' + left - 10);
    unsigned int c2 = (right < 10 ? '0' + right : 'a' + right - 10);
    return (c1 << 8) + c2;
}

boolean fillBlock(char **str, Block *block, Status *state, unsigned long long *numBits)
{
    if (*state == FINISH) {
        return false; // Tamat
    }

    // Bikin padding terakhir :)
    if (*state == PAD0 || *state == PAD1) {
        // Tambahin padding berupa bit 0
        for (int i = 0; i < 7; i++) {
            block->u64[i] = 0x0000000000000000;
        }

        if (*state == PAD1) {
            // 0x80 = 10000000
            // Tambahin satu bit 1 sebelum padding
            block->u8[0] = 0x80;
        }

        // Taroh panjang dari string
        block->u64[7] = byteSwap64(*numBits);
        *state = FINISH; // Yay tamat
        return true;     // Padding diproses dulu
    }

    unsigned long long numBytes;

    // Baca sampai akhir string
    for (numBytes = 0; numBytes < 64; numBytes++) {
        if (**str == '\0') {
            break;
        }
        block->u8[numBytes] = **str;
        (*str)++;
    }

    *numBits += numBytes * 8; // Panjang dari stringnya

    // Bisa taroh panjang dari string di paddingnya
    if (numBytes < 56) {
        // 0x80 = 10000000
        // Tambahin satu bit 1 sebelum padding
        block->u8[numBytes] = 0x80;
        numBytes++;

        // Tambahin padding berupa bit 0
        while (numBytes < 56) {
            block->u8[numBytes] = 0x00;
            numBytes++;
        }

        // Taroh panjang dari string
        block->u64[7] = byteSwap64(*numBits);
        *state = FINISH; // Yay tamat
    }
    else if (numBytes < 64) {
        *state = PAD0;

        // 0x80 = 10000000
        // Tambahin satu bit 1 sebelum padding
        block->u8[numBytes] = 0x80;
        numBytes++;

        // Tambahin padding berupa bit 0
        while (numBytes < 64) {
            block->u8[numBytes] = 0x00;
            numBytes++;
        }
    }
    else if (**str == '\0') {
        // Akhir string
        // Tambahin padding nanti
        *state = PAD1;
    }

    return true; // Padding diproses dulu
}

Hash calculateHash(char *str)
{
    /**
     * Konstanta entah apa ini
     * Katanya sih bikin jadi secure
     * Mbuh sih
     * 
     * I'm quoting:
     * These words represent the first thirty-two bits of the fractional parts of
     * the cube roots of the first sixty-four prime numbers
     */
    unsigned int K[] =
        {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
            0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
            0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
            0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
            0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
            0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
            0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
            0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
            0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
    /**
     * Value hash awal
     *
     * I'm quoting:
     * These words were obtained by taking the first thirty-two bits of the fractional parts of the square
     * roots of the first eight prime numbers.
     *
     * Apa coba... T-T
     * Kalo aku ubah jadi apa yah.....
     */
    unsigned int hash[8] = {
        0x6a09e667,
        0xbb67ae85,
        0x3c6ef372,
        0xa54ff53a,
        0x510e527f,
        0x9b05688c,
        0x1f83d9ab,
        0x5be0cd19,
    };

    Block strBlock;
    Status state = READ;
    unsigned long long numBits = 0;
    char *now = str;
    while (fillBlock(&now, &strBlock, &state, &numBits)) {
        // Step 0: Harus banget ngelihatin mesin pake endian apa nggak yah...
        unsigned int copyBlock[64];
        for (int i = 0; i < 16; i++) {
            if (endianCheck()) {
                copyBlock[i] = strBlock.u32[i];
            }
            else {
                copyBlock[i] = byteSwap32(strBlock.u32[i]);
            }
        }

        // Step 1: Opo iki
        for (int i = 16; i < 64; i++) {
            copyBlock[i] = sig1(copyBlock[i - 2]) + copyBlock[i - 7] + sig0(copyBlock[i - 15]) + copyBlock[i - 16];
        }

        // Step 2: oh cuma bikin temp
        unsigned int tempHash[8];
        for (int i = 0; i < 8; i++) {
            tempHash[i] = hash[i];
        }

        // Step 3: Walah ora nggenah temen
        for (int i = 0; i < 64; i++) {
            unsigned int T1 = tempHash[7] + SIG1(tempHash[4]) + chooseBit(tempHash[4], tempHash[5], tempHash[6]) + K[i] + copyBlock[i];
            unsigned int T2 = SIG0(tempHash[0]) + majorBit(tempHash[0], tempHash[1], tempHash[2]);
            for (int j = 7; j >= 1; j--) {
                tempHash[j] = tempHash[j - 1];
            }
            tempHash[4] += T1;
            tempHash[0] = T1 + T2;
        }

        // Step 4: oh cuma tambah temp
        // Ini sengaja bisa overflow kan ya? Kalo kenapa-napa aku salahin yang bikin algoritma
        for (int i = 0; i < 8; i++) {
            hash[i] += tempHash[i];
        }
    }

    Hash result;
    for (int i = 0; i < 8; i++) {
        unsigned int temp = hash[i];
        for (int j = 3; j >= 0; j--) {
            unsigned int c = temp & 0xFF;
            unsigned int hex = convertToHex(c);
            result.hex[i * 8 + j * 2] = (hex >> 8) & 0xFF;
            result.hex[i * 8 + j * 2 + 1] = hex & 0xFF;
            temp >>= 8;
        }
    }
    result.hex[64] = '\0';
    return result;
}

boolean endianCheck()
{
    unsigned int num = 1;
    return !(*(char *)&num);
}

// Magic function :>
unsigned int sig0(unsigned int x)
{
    return (rotateRight(x, 7) ^ rotateRight(x, 18) ^ shiftRight(x, 3));
};

// Magic function :>
unsigned int sig1(unsigned int x)
{
    return (rotateRight(x, 17) ^ rotateRight(x, 19) ^ shiftRight(x, 10));
};

// Magic function :>
unsigned int SIG0(unsigned int x)
{
    return (rotateRight(x, 2) ^ rotateRight(x, 13) ^ rotateRight(x, 22));
};

// Magic function :>
unsigned int SIG1(unsigned int x)
{
    return (rotateRight(x, 6) ^ rotateRight(x, 11) ^ rotateRight(x, 25));
};

// Untuk setiap bit: if x then y else z
unsigned int chooseBit(unsigned int x, unsigned int y, unsigned int z)
{
    return ((x & y) ^ (~(x)&z));
};

// Untuk setiap bit: if jumlah bit 1 > jumlah bit 2 then 1 else 0
unsigned int majorBit(unsigned int x, unsigned int y, unsigned int z)
{
    return ((x & y) ^ (x & z) ^ (y & z));
};

// Shift bit ke kanan
unsigned int shiftRight(unsigned int x, unsigned int a)
{
    return (x >> a);
};

// Shift bit ke kanan, tapi yang di-shift jadi di kiri
unsigned int rotateRight(unsigned int x, unsigned int a)
{
    return (x >> a) | (x << (32 - a));
};