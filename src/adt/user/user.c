#include "adt/user/user.h"

User createUser(const char *user_id, const char *username, const char *password, int karma, DateTime created_at, int post_count, int comment_count, int follower_count, int following_count)
{
    User u;
    strNCopy(u.user_id, user_id, MAX_ID);
    strNCopy(u.username, username, MAX_LENGTH);
    strNCopy(u.password, password, MAX_PASSWORD);
    u.karma = karma;
    u.created_at = created_at;
    u.post_count = post_count;
    u.comment_count = comment_count;
    u.follower_count = follower_count;
    u.following_count = following_count;
    return u;
}