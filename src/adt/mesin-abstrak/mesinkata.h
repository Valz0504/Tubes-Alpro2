/* File: mesinkata.h */
/* Definisi Mesin Word: Model Akuisisi Versi I */

#ifndef __MESINKATA_H__
#define __MESINKATA_H__

// #include "../boolean.h"
#include "adt/boolean.h"
// #include "mesinkarakter.h"
#include "adt/mesin-abstrak/mesinkarakter.h"

#define NMax 2048
#define BLANK ' '
#define NEWLINE '\n'
#define COMMA ','
#define QUOTATION '"'
#define DASH '-'
#define COLON ':'

typedef struct
{
   char TabWord[NMax]; /* container penyimpan kata, indeks yang dipakai [0..NMax-1] */
   int Length;
} Word;

/* State Mesin Word */
extern boolean EndWord;
extern Word currentWord;

void IgnoreBlanks();

void STARTWORD(char *filename);

void ADVWORD();

void CopyWord();

#endif