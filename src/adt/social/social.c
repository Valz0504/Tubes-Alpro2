#include "adt/social/social.h"

social createSocial(const char* follower_id, const char* following_id)
{
    social s;
    snprintf(FollowerId(s), MAX_ID, "%s", follower_id);
    snprintf(FollowingId(s), MAX_ID, "%s", following_id);
    return s;
}