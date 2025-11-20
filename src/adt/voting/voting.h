#ifndef VOTING_H
#define VOTING_H
#include "adt/user/user.h"
#include "utils/string/string.h"
#include <stdio.h>

typedef struct
{
    int user_id;
    char target_type[MAX_LENGTH + 1];
    char target_id[MAX_ID + 1];
    char vote_type[MAX_LENGTH + 1];
} Voting;

#define UserIdVote(v) (v).user_id
#define TargetType(v) (v).target_type
#define TargetId(v) (v).target_id
#define VoteType(v) (v).vote_type

Voting createVoting(int user_id, const char *target_type, const char *target_id, const char *vote_type);

#endif