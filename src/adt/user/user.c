#include "adt/user/user.h"

User createUser(const char *user_id, const char *username, const char *password, int karma, DateTime created_at, LinkedListStr post, int comment_count, LinkedListStr follower, LinkedListStr following)
{
    User u;
    strNCopy(u.user_id, user_id, MAX_ID);
    strNCopy(u.username, username, MAX_LENGTH);
    strNCopy(u.password, password, MAX_PASSWORD);
    u.karma = karma;
    u.created_at = created_at;
    u.post = post;
    u.comment_count = comment_count;
    u.follower = follower;
    u.following = following;
    return u;
}

boolean isFollowing(User user, const char* targetUserID) {
    for (int i = 0; i < LinkedListStr_length(user.following); i++) {
        if (strCompare(LinkedListStr_getElement(user.following, i), targetUserID) == 0) {
            return true;
        }
    }
    return false;
}