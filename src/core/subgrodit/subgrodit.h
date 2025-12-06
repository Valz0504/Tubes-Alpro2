#ifndef SUBGRODIT_H
#define SUBGRODIT_H
#include "adt/user/user.h"
#include "adt/mesin-abstrak/mesinkata.h"
#include "utils/string/string.h"
#include <stdio.h>

typedef struct
{
    char subgrodit_id[MAX_ID + 1];
    char nama[MAX_LENGTH + 1];
} Subgrodit;

#define SubgroditId(sg) (sg).subgrodit_id
#define NamaSubgrodit(sg) (sg).nama

void runCreateSubgrodit(Word wName);

Subgrodit createSubgrodit(const char *subgrodit_id, const char *nama);

int findSubgrodditIndex(Word wName);

void runViewSubgrodit(Word wName, Word wMode, Word wOrder);

void runViewAllSubgroddit();

#endif
