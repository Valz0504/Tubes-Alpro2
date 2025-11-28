#ifndef USERS_H
#define USERS_H

#include <stdio.h>
#include "adt/linked-list/linked-list-user.h"
#include "adt/mesin-abstrak/mesinkata.h"
#include "adt/boolean.h"

extern Word username;
extern Word password;

void registerUser(LinkedListUser* listUser);
void loginUser(LinkedListUser listUser);
void logoutUser();
void quit();

#endif