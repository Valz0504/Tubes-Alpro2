#ifndef PROFIL_H
#define PROFIL_H

#include <stdio.h>
#include "adt/linked-list/linked-list-user.h"
#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-social.h"
#include "adt/mesin-abstrak/mesinkata.h"
#include "adt/boolean.h"
#include "adt/mesin-abstrak/config.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include "adt/graph/graph-social.h"
#include "adt/social/social.h"

// Helper functions
int countCommentsInTree(TreeComment *tree, const char *userId);
int countUserComments(const char *userId);
int countUserPosts(const char *userId);
void getRecentPosts(const char *userId, Post recentPosts[], int *count);

// Display functions
void showProfil(User user);
void showPost(Post post);
void showList(LinkedListStr list);
void validasiProfil(LinkedListUser listUser, Word username);

#endif