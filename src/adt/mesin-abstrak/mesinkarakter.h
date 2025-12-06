/* File: mesinkarakter.h */
/* Definisi Mesin Karakter */

#ifndef __MESIN_KAR_H_
#define __MESIN_KAR_H_

// #include "../boolean.h"
#include "adt/boolean.h"

#define MARK ';'
/* State Mesin */
extern char currentChar;
extern boolean EOP;
extern boolean isFileMode;

void START(char *filename);

void ADV();

#endif