#ifndef USER_H
#define USER_H
#include "adt/datetime/datetime.h"
#include "adt/linked-list/linked-list-str.h"
#include "utils/string/string.h"
#include <stdio.h>

#define MAX_ID 50
#define MAX_LENGTH 255
#define MAX_PASSWORD 20

typedef struct User {
    char user_id[MAX_ID + 1];
    char username[MAX_LENGTH + 1];
    char password[MAX_LENGTH + 1]; // Dibuat besarnya MAX_LENGTH untuk menyimpan hashing
    int karma;
    DateTime created_at;
} User;

#define userId(u) (u).user_id
#define username(u) (u).username
#define password(u) (u).password
#define karma(u) (u).karma
#define createdAt(u) (u).created_at

/***************** CONSTRUCTOR *****************/

/**
 * Create a User object with specified values.
 * Initializes a User structure with the provided information.
 * The password can be stored as plain text or hashed depending on system configuration.
 *
 * @param user_id unique identifier for the user
 * @param username the username for the user (must be unique)
 * @param password the password for the user (plain text or hashed)
 * @param karma the karma points of the user (can be positive or negative)
 * @param created_at the DateTime when the user account was created
 * @return a User object with the specified values
 */
User createUser(const char *user_id, const char *username, const char *password, int karma, DateTime created_at);

#endif