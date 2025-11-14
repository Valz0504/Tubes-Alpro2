#include "adt/user/user.h"

User createUser(const char* user_id, const char* username, const char* password, int karma, DateTime created_at)
{
    User u;
    snprintf(u.user_id, MAX_ID, "%s", user_id);
    snprintf(u.username, MAX_LENGTH, "%s", username);
    snprintf(u.password, MAX_PASSWORD, "%s", password);
    u.karma = karma;
    u.created_at = created_at;
    return u;
}