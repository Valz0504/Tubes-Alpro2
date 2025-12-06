#ifndef CORESOCIAL_H
#define CORESOCIAL_H

#include "adt/graph/graph-social.h"
#include "adt/linked-list/linked-list-user.h"

#define MAX_FRIEND_DEPTH 3

void follow(const char *username);

void unfollow(const char *username);

void followers(const char *username);

void following(const char *username);

void friendRecommendation();

#endif