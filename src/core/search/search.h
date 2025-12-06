#ifndef SEARCH_H
#define SEARCH_H

#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-subgrodit.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/trie/trie.h"

void initializeDictionary(LinkedListUser listUser, LinkedListPost listPost, LinkedListSubgroddit listSubgroddit);

int outputAllEntry(Trie *dictionary, int number);

int outputAllPost(Trie *dictionary, int number);

void searchUser(const char *username);

void searchPost(const char *postTitle);

void searchSubgroddit(const char *subgrodditName);
#endif