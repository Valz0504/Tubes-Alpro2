/* File: mesinkata.h */
/* Definisi Mesin Word: Model Akuisisi Versi I */

#ifndef __MESINKATA_H__
#define __MESINKATA_H__

// #include "../boolean.h"
#include "adt/boolean.h"
// #include "mesinkarakter.h"
#include "adt/mesin-abstrak/mesinkarakter.h"

#define MAX_WORD 2048
#define BLANK ' '
#define NEWLINE '\n'
#define COMMA ','
#define QUOTATION '"'
#define DASH '-'
#define COLON ':'

typedef struct Word
{
   char TabWord[MAX_WORD]; /* container penyimpan kata, indeks yang dipakai [0..MAX_WORD-1] */
   int Length; 
} Word;

/* State Mesin Word */
extern boolean EndWord;
extern Word currentWord;

void IgnoreBlanks();

void STARTWORD(char *filename);

void ADVWORD();

void CopyWord();

void RESETWORD();

char* wordToString(Word w);

boolean isWordEqual(Word w, char *str);

boolean isStringInteger(Word w);

#endif