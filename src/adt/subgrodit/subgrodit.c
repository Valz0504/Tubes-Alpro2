#include "adt/subgrodit/subgrodit.h"

Subgrodit createSubgrodit(const char* subgrodit_id, const char* nama)
{
    Subgrodit sg;
    snprintf(SubgroditId(sg), MAX_ID, "%s", subgrodit_id);
    snprintf(NamaSubgrodit(sg), MAX_LENGTH, "%s", nama);
    return sg;
}