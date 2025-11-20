#include "adt/subgrodit/subgrodit.h"

Subgrodit createSubgrodit(const char *subgrodit_id, const char *nama)
{
    Subgrodit sg;
    strNCopy(SubgroditId(sg), subgrodit_id, MAX_ID);
    strNCopy(NamaSubgrodit(sg), nama, MAX_LENGTH);
    return sg;
}