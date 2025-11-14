#include "adt/voting/voting.h"

Voting createVoting(int user_id, const char* target_type, const char* target_id, const char* vote_type)
{
    Voting v;
    UserIdVote(v) = user_id;
    snprintf(TargetType(v), MAX_LENGTH, "%s", target_type);
    snprintf(TargetId(v), MAX_ID, "%s", target_id);
    snprintf(VoteType(v), MAX_LENGTH, "%s", vote_type);
    return v;
}