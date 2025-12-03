#ifndef USERS_H
#define USERS_H

#include <stdio.h>
#include "adt/linked-list/linked-list-user.h"
#include "adt/mesin-abstrak/mesinkata.h"
#include "adt/mesin-abstrak/config.h"
#include "utils/string/string.h"
#include "utils/hash/sha256.h"
#include "adt/boolean.h"
#include <time.h>

extern Word username;
extern Word password;

/***************** USER AUTHENTICATION FUNCTIONS *****************/

/**
 * Register a new user in the system.
 * Prompts for username and password, validates input, checks for duplicates,
 * generates a unique user ID, and adds the new user to the list.
 * Automatically hashes the password if hashing is enabled.
 *
 * @param listUser pointer to the LinkedListUser to add the new user to
 */
void registerUser(LinkedListUser* listUser);

/**
 * Authenticate and log in an existing user.
 * Prompts for username and password, verifies credentials against the user list,
 * and sets the activeUserId global variable if authentication is successful.
 * Handles both hashed and plain-text passwords based on system configuration.
 *
 * @param listUser the LinkedListUser containing all registered users
 */
void loginUser(LinkedListUser listUser);

/**
 * Log out the currently active user.
 * Clears the activeUserId global variable and displays a logout message.
 * Does nothing if no user is currently logged in.
 */
void logoutUser();

/**
 * Exit the application.
 * Performs cleanup operations and terminates the program.
 * May prompt for confirmation or save data before exiting.
 */
void quit();

#endif