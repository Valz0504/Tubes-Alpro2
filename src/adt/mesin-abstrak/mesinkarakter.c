/* File: mesinkar.c */
/* Implementasi Mesin Karakter */

#include <stdio.h>
// #include "mesinkarakter.h"
#include "adt/mesin-abstrak/mesinkarakter.h"

char currentChar;
boolean EOP;
boolean isFileMode;

static FILE *pita;
static int retval;

void START(char *filename)
{
    if (filename == NULL) {
       pita = stdin;
       isFileMode = false;
    } else {
       pita = fopen(filename, "r");
       isFileMode = true;
    }
    ADV();
}

void ADV()
{
    retval = fscanf(pita, "%c", &currentChar);

    if (retval == EOF) {
       EOP = true;
       if (isFileMode) fclose(pita);
       return;
    }

    if (!isFileMode) {
       EOP = (currentChar == MARK);
    } else {
       EOP = false;
    }
}
