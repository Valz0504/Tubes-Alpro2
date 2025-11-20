#ifndef SUBGRODIT_H
#define SUBGRODIT_H
#include <stdio.h>
#include "adt/user/user.h"
#include "adt/mesin-abstrak/mesinkata.h"

typedef struct
{
    char subgrodit_id[MAX_ID];
    char nama[MAX_LENGTH];
}Subgrodit;

#define SubgroditId(sg)      (sg).subgrodit_id
#define NamaSubgrodit(sg)    (sg).nama

Subgrodit createSubgrodit(const char* subgrodit_id, const char* nama);

int findSubgrodditIndex(Word wName);

#endif
