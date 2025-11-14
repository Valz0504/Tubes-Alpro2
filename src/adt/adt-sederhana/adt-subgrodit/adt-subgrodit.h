#include <stdio.h>
#include "adt-user/adt-user.h"

typedef struct
{
    char subgrodit_id[MAX_ID];
    char nama[MAX_LENGTH];
}subgrodit;

#define SubgroditId(sg)      (sg).subgrodit_id
#define NamaSubgrodit(sg)    (sg).nama

subgrodit createSubgrodit(const char* subgrodit_id, const char* nama);