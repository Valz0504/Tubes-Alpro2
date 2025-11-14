#ifndef SOCIAL_H
#define SOCIAL_H
#include <stdio.h>
#include "adt/user/user.h"

typedef struct
{
    char follower_id[MAX_ID];
    char following_id[MAX_ID];
}Social;

#define FollowerId(s)    (s).follower_id
#define FollowingId(s)   (s).following_id

Social createSocial(const char* follower_id, const char* following_id);

#endif