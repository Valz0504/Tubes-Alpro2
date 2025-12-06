#include "adt/social/social.h"

Social createSocial(const char *follower_id, const char *following_id)
{
    Social s;
    strNCopy(FollowerId(s), follower_id, MAX_ID);
    strNCopy(FollowingId(s), following_id, MAX_ID);
    return s;
}