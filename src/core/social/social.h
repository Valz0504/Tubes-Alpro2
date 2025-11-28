#ifndef CORESOCIAL_H
#define CORESOCIAL_H

#include "adt/graph/graph-social.h"
#include "adt/linked-list/linked-list-user.h"

#define MAX_FRIEND_DEPTH 3

extern GraphSocial graphSocial;

void follow(const char *currentUsername, const char *followedUsername);

void unfollow(const char *currentUsername, const char *followedUsername);

void followers(const char *username);

void following(const char *username);

void friendRecomendation(const char *username);

#endif