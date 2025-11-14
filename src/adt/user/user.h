#ifndef USER_H
#define USER_H
#include <stdio.h>
#include "adt/datetime/datetime.h"

#define MAX_ID 50
#define MAX_LENGTH 255
#define MAX_PASSWORD 20

typedef struct User
{
    char user_id[MAX_ID];
    char username[MAX_LENGTH];
    char password[MAX_PASSWORD];
    int karma;
    DateTime created_at;
}User;

#define userId(u)        (u).user_id
#define username(u)      (u).username
#define password(u)      (u).password
#define karma(u)        (u).karma
#define createdAt(u)    (u).created_at

User createUser(const char* user_id, const char* username, const char* password, int karma, DateTime created_at);

#endif