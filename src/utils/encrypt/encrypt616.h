#ifndef ENCRYPT616_H
#define ENCRYPT616_H

#include "adt/mesin-abstrak/mesinkata.h"
#include "utils/string/string.h"

#define MINCHARCODE 33
#define MAXCHARCODE 64

/**
 * Mengenkripsi suatu string menjadi string lain
 * Langkah-langkah:
 * 1. Acak-acak posisi karakter string
 * 2. Caesar chiper tapi lebih aneh (bukan caesar chiper sih, tapi masih geser-geser nilai karakter)
 * 3. Tukeran bit random dengan dua yang lain hehe
 * 4. Caesar chiper lagi because why not
 * 5. Acak-acak lagi biar pusing
 * 6. Pastikan tidak ada karakter yang merusak mesin kata
 */
Word encryptWord(Word word);

/**
 * Mendekripsi suatu string menjadi string aslinya
 * Langkah-langkahnya adalah kebalikan dari langkah-langkah berikut:
 * 1. Acak-acak posisi karakter string
 * 2. Caesar chiper tapi lebih aneh (bukan caesar chiper sih, tapi masih geser-geser nilai karakter)
 * 3. Tukeran bit random dengan dua yang lain hehe
 * 4. Caesar chiper lagi because why not
 * 5. Acak-acak lagi biar pusing
 * 6. Pastikan tidak ada karakter yang merusak mesin kata
 */
Word decryptWord(Word word);

#endif