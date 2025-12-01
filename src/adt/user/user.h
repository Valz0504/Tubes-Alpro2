#ifndef USER_H
#define USER_H
#include "adt/datetime/datetime.h"
#include "adt/linked-list/linked-list-str.h"
#include "utils/string/string.h"
#include <stdio.h>

#define MAX_ID 50
#define MAX_LENGTH 255
#define MAX_PASSWORD 20

typedef struct PostUser {
    int post_count;
    LinkedListStr post_id;
} PostUser;

typedef struct Follower {
    int follower_count;
    LinkedListStr follower_id;
} Follower;

typedef struct Following {
    int following_count;
    LinkedListStr following_id;
} Following;

typedef struct User {
    char user_id[MAX_ID + 1];
    char username[MAX_LENGTH + 1];
    char password[MAX_PASSWORD + 1];
    int karma;
    DateTime created_at;
    LinkedListStr post;
    int comment_count;
    LinkedListStr follower;
    LinkedListStr following;
} User;

#define userId(u) (u).user_id
#define username(u) (u).username
#define password(u) (u).password
#define karma(u) (u).karma
#define createdAt(u) (u).created_at
#define postCount(u) LinkedListStr_length((u).post)
#define commentCount(u) (u).comment_count
#define followerCount(u) LinkedListStr_length((u).follower)
#define followingCount(u) LinkedListStr_length((u).following)
    
User createUser(const char *user_id, const char *username, const char *password, int karma, DateTime created_at, LinkedListStr post, int comment_count, LinkedListStr follower, LinkedListStr following);

boolean isFollowing(User user, const char* targetUserID);

#endif