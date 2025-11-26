#include "adt/voting/voting.h"

Voting createVotingPost(char* user_id, const char *post_id, const char *vote_type) {
    Voting v;
    sprintf(v.user_id, "%s", user_id);
    strNCopy(TargetType(v), "POST", MAX_LENGTH);
    strNCopy(VoteType(v), vote_type, MAX_LENGTH);
    strNCopy(TargetId(v).post_id, post_id, 20);
    return v;
}

Voting createVotingComment(char* user_id, int comment_id, const char *vote_type) {
    Voting v;
    sprintf(v.user_id, "%s", user_id);
    strNCopy(TargetType(v), "COMMENT", MAX_LENGTH);
    strNCopy(VoteType(v), vote_type, MAX_LENGTH);
    TargetId(v).comment_id = comment_id;
    return v;
}
