#ifndef USER_H
#define USER_H
#include "adt/datetime/datetime.h"
#include "utils/string/string.h"
#include <stdio.h>

#define MAX_ID 50
#define MAX_LENGTH 255
#define MAX_PASSWORD 20

typedef struct User {
    char user_id[MAX_ID + 1];
    char username[MAX_LENGTH + 1];
    char password[MAX_PASSWORD + 1];
    int karma;
    DateTime created_at;
    int post_count;
    int comment_count;
    int follower_count;
    int following_count;


} User;

#define userId(u) (u).user_id
#define username(u) (u).username
#define password(u) (u).password
#define karma(u) (u).karma
#define createdAt(u) (u).created_at
#define postCount(u) (u).post_count
#define commentCount(u) (u).comment_count
#define followerCount(u) (u).follower_count
#define followingCount(u) (u).following_count

User createUser(const char *user_id, const char *username, const char *password, int karma, DateTime created_at, int post_count, int comment_count, int follower_count, int following_count);

#endif