#include "utils/encrypt/encrypt616.h"
#include "adt/mesin-abstrak/mesinkata.h"
#include "utils/string/string.h"
#include <stdio.h>
#include <stdlib.h>

static char avoidedChar[] = {
    '\"',
    ',',
    ';'
};

Word encryptWord(Word word)
{
    int n = word.Length;

    Word encrypted;
    // 0. Pecah jadi 2 supaya dijamin aman
    for (int i = 0; i < n; i++) {
        encrypted.TabWord[2 * i] = (word.TabWord[i] & 0xF0) >> 4;
        encrypted.TabWord[2 * i + 1] = word.TabWord[i] & 0x0F;
    }
    n *= 2;
    encrypted.Length = n;

    // 1. Acak-acak posisi karakter string
    for (int i = 0, j = 1; i < n; i++, j = (j + 2 * i) % n) {
        if (i == j) continue;
        encrypted.TabWord[i] ^= encrypted.TabWord[j];
        encrypted.TabWord[j] ^= encrypted.TabWord[i];
        encrypted.TabWord[i] ^= encrypted.TabWord[j];
    }
    // 2. Caesar chiper tapi lebih aneh
    for (int i = 0; i < n; i++) {
        encrypted.TabWord[i] = (encrypted.TabWord[i] + i * 57) % MAXCHARCODE;
    }
    // 3. Tukeran bit random dengan dua yang lain hehe
    for (int i = 0; i < n / 2; i++) {
        int j = (i + 1) % (n / 2);
        int k = (i + n / 2) % n;
        if (i != j) encrypted.TabWord[i] ^= encrypted.TabWord[j];
        if (i != k) encrypted.TabWord[i] ^= encrypted.TabWord[k];
        if (j != i) encrypted.TabWord[j] ^= encrypted.TabWord[i];
        if (k != i) encrypted.TabWord[k] ^= encrypted.TabWord[i];
        if (i != j) encrypted.TabWord[i] ^= encrypted.TabWord[j];
        if (i != k) encrypted.TabWord[i] ^= encrypted.TabWord[k];
    }
    // 4. Caesar chiper lagi why not
    for (int i = 0; i < n; i++) {
        if (i & 1) {
            encrypted.TabWord[i] = (encrypted.TabWord[i] + 25) % MAXCHARCODE;
        }
        else {
            encrypted.TabWord[i] = (encrypted.TabWord[i] + 39) % MAXCHARCODE;
        }
    }
    // 5. Acak-acak lagi biar pusing
    for (int i = 0, j = 1; i < n; i++, j = (j + i) % n) {
        if (i == j) continue;
        encrypted.TabWord[i] ^= encrypted.TabWord[j];
        encrypted.TabWord[j] ^= encrypted.TabWord[i];
        encrypted.TabWord[i] ^= encrypted.TabWord[j];
    }
    // 6. Pastikan tidak ada karakter yang merusak mesin kata
    for (int i = 0; i < n; i++) {
        encrypted.TabWord[i] += MINCHARCODE;

        for (int j = 0; j < (int)(sizeof(avoidedChar) / sizeof(char)); j++) {
            if (encrypted.TabWord[i] >= avoidedChar[j]) {
                encrypted.TabWord[i]++;
            }
        }
    }
    return encrypted;
}

Word decryptWord(Word encrypted)
{
    int n = encrypted.Length;
    // 6. Pastikan tidak ada karakter yang merusak mesin kata
    for (int i = 0; i < n; i++) {
        for (int j = (int)(sizeof(avoidedChar) / sizeof(char)) - 1; j >= 0; j--) {
            if (encrypted.TabWord[i] > avoidedChar[j]) {
                encrypted.TabWord[i]--;
            }
        }

        encrypted.TabWord[i] -= MINCHARCODE;
    }

    // 5. Acak-acak lagi biar pusing
    int p = 1;
    for (int i = 0; i < n; i++) {
        p = (p + i) % n;
    }
    for (int i = n - 1, j = p; i >= 0; i--, j = (j - i - 1 + 2 * n) % n) {
        if (i == j) continue;
        encrypted.TabWord[i] ^= encrypted.TabWord[j];
        encrypted.TabWord[j] ^= encrypted.TabWord[i];
        encrypted.TabWord[i] ^= encrypted.TabWord[j];
    }
    // 4. Caesar chiper lagi why not
    for (int i = 0; i < n; i++) {
        if (i & 1) {
            encrypted.TabWord[i] = (encrypted.TabWord[i] + MAXCHARCODE - 25) % MAXCHARCODE;
        }
        else {
            encrypted.TabWord[i] = (encrypted.TabWord[i] + MAXCHARCODE - 39) % MAXCHARCODE;
        }
    }
    // 3. Tukeran bit random dengan dua yang lain hehe
    for (int i = n / 2 - 1; i >= 0; i--) {
        int j = (i + 1) % (n / 2);
        int k = (i + n / 2) % n;
        if (i != k) encrypted.TabWord[i] ^= encrypted.TabWord[k];
        if (i != j) encrypted.TabWord[i] ^= encrypted.TabWord[j];
        if (k != i) encrypted.TabWord[k] ^= encrypted.TabWord[i];
        if (j != i) encrypted.TabWord[j] ^= encrypted.TabWord[i];
        if (i != k) encrypted.TabWord[i] ^= encrypted.TabWord[k];
        if (i != j) encrypted.TabWord[i] ^= encrypted.TabWord[j];
    }
    // 2. Caesar chiper tapi lebih aneh
    for (int i = 0; i < n; i++) {
        encrypted.TabWord[i] = (encrypted.TabWord[i] - i * 57 % MAXCHARCODE + 2 * MAXCHARCODE) % MAXCHARCODE;
    }
    // 1. Acak-acak posisi karakter string
    p = 1;
    for (int i = 0; i < n; i++) {
        p = (p + 2 * i) % n;
    }
    for (int i = n - 1, j = p; i >= 0; i--, j = (j - 2 * i - 2 + 2 * n) % n) {
        if (i == j) continue;
        encrypted.TabWord[i] ^= encrypted.TabWord[j];
        encrypted.TabWord[j] ^= encrypted.TabWord[i];
        encrypted.TabWord[i] ^= encrypted.TabWord[j];
    }

    // 0. Pecah jadi 2 supaya dijamin aman
    n /= 2;
    Word word;
    word.Length = n;
    for (int i = 0; i < n; i++) {
        word.TabWord[i] = (encrypted.TabWord[2 * i] << 4) | encrypted.TabWord[2 * i + 1];
    }

    return word;
}
