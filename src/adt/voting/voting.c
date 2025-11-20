#include "adt/voting/voting.h"

Voting createVoting(int user_id, const char *target_type, const char *target_id, const char *vote_type)
{
    Voting v;
    UserIdVote(v) = user_id;
    strNCopy(TargetType(v), target_type, MAX_LENGTH);
    strNCopy(TargetId(v), target_id, MAX_ID);
    strNCopy(VoteType(v), vote_type, MAX_LENGTH);
    return v;
}