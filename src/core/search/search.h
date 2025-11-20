#ifndef SEARCH_H
#define SEARCH_H

#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-subgrodit.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/trie/trie.h"

extern Trie usernameDictionary;
extern Trie postTitleDictionary;
extern Trie subgrodditNameDictionary;

void initializeDictionary(LinkedListUser listUser, LinkedListPost listPost, LinkedListSubgroddit listSubgroddit);

void searchUser(const char *username);

int outputUsername(Trie* dictionary, int number);

void searchPost(const char *postTitle);

void searchSubgroddit(const char *subgrodditName);
#endif