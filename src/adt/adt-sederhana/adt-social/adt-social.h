#include <stdio.h>
#include "adt-user/adt-user.h"

typedef struct
{
    char follower_id[MAX_ID];
    char following_id[MAX_ID];
}social;

#define FollowerId(s)    (s).follower_id
#define FollowingId(s)   (s).following_id

social createSocial(const char* follower_id, const char* following_id);