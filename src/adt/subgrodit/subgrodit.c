#include "adt/subgrodit/subgrodit.h"

subgrodit createSubgrodit(const char* subgrodit_id, const char* nama)
{
    subgrodit sg;
    snprintf(SubgroditId(sg), MAX_ID, "%s", subgrodit_id);
    snprintf(NamaSubgrodit(sg), MAX_LENGTH, "%s", nama);
    return sg;
}