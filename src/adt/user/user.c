#include "adt/user/user.h"

User createUser(const char *user_id, const char *username, const char *password, int karma, DateTime created_at)
{
    User u;
    strNCopy(u.user_id, user_id, MAX_ID);
    strNCopy(u.username, username, MAX_LENGTH);
    strNCopy(u.password, password, MAX_PASSWORD);
    u.karma = karma;
    u.created_at = created_at;
    return u;
}