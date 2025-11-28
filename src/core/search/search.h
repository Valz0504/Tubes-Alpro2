#ifndef SEARCH_H
#define SEARCH_H

#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-subgrodit.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/trie/trie.h"

extern Trie globalUsernameDictionary;
extern Trie globalPostTitleDictionary;
extern Trie globalSubgrodditNameDictionary;

int outputAllEntry(Trie *dictionary, int number);

void initializeDictionary(LinkedListUser listUser, LinkedListPost listPost, LinkedListSubgroddit listSubgroddit);

void searchUser(const char *username);

void searchPost(const char *postTitle);

void searchSubgroddit(const char *subgrodditName);
#endif