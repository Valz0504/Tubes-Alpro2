#ifndef SOCIAL_H
#define SOCIAL_H
#include "adt/user/user.h"
#include "utils/string/string.h"
#include <stdio.h>

typedef struct
{
    char follower_id[MAX_ID + 1];
    char following_id[MAX_ID + 1];
} Social;

#define FollowerId(s) (s).follower_id
#define FollowingId(s) (s).following_id

Social createSocial(const char *follower_id, const char *following_id);

#endif