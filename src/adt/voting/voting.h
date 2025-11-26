#ifndef VOTING_H
#define VOTING_H
#include "adt/user/user.h"
#include "utils/string/string.h"
#include <stdio.h>

typedef struct
{
    char user_id[MAX_ID + 1];
    char target_type[MAX_LENGTH + 1];
    char vote_type[MAX_LENGTH + 1];
    union {
        char post_id[20];    // untuk target_type = POST
        int comment_id;      // untuk target_type = COMMENT
    } target_id;
} Voting;

#define UserIdVote(v) (v).user_id
#define TargetType(v) (v).target_type
#define TargetId(v) (v).target_id
#define VoteType(v) (v).vote_type

Voting createVotingPost(char* user_id, const char *post_id, const char *vote_type);
Voting createVotingComment(char* user_id, int comment_id, const char *vote_type);

#endif