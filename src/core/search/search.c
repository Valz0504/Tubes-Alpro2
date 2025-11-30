#include "core/search/search.h"
#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-subgrodit.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/trie/trie.h"

Trie globalUsernameDictionary;
Trie globalPostTitleDictionary;
Trie globalSubgrodditNameDictionary;

int outputAllEntry(Trie *dictionary, int number)
{
    if (dictionary == NULL) return number;
    if (!strIsEmpty(dictionary->value)) {
        printf("%d. %s\n", number++, dictionary->value);
    }
    for (int i = 0; i < TRIE_CHAR; i++) {
        if (dictionary->next[i] != NULL) {
            number = outputAllEntry(dictionary->next[i], number);
        }
    }
    return number;
}

void initializeDictionary(LinkedListUser listUser, LinkedListPost listPost, LinkedListSubgroddit listSubgroddit)
{
    static boolean hasBeenInitialized = false;

    // Initialize username dictionary
    if (hasBeenInitialized) Trie_free(&globalUsernameDictionary);
    globalUsernameDictionary = Trie_create();
    globalUsernameDictionary.caseSensitive = false;
    LinkedListUserNode *userNode = listUser.front;
    while (userNode != NULL) {
        Trie_insert(&globalUsernameDictionary, userNode->value.username);
        userNode = userNode->next;
    }

    // Initialize post title dictionary
    if (hasBeenInitialized) Trie_free(&globalPostTitleDictionary);
    globalPostTitleDictionary = Trie_create();
    globalPostTitleDictionary.caseSensitive = false;
    LinkedListPostNode *postNode = listPost.front;
    while (postNode != NULL) {
        Trie_insert(&globalPostTitleDictionary, postNode->value.title);
        postNode = postNode->next;
    }

    // Initialize subgroddit name dictionary
    if (hasBeenInitialized) Trie_free(&globalSubgrodditNameDictionary);
    globalSubgrodditNameDictionary = Trie_create();
    globalSubgrodditNameDictionary.caseSensitive = false;
    LinkedListSubgrodditNode *subgrodditNode = listSubgroddit.front;
    while (subgrodditNode != NULL) {
        Trie_insert(&globalSubgrodditNameDictionary, subgrodditNode->value.nama);
        subgrodditNode = subgrodditNode->next;
    }

    hasBeenInitialized = true;
}

void searchUser(const char *username)
{
    printf("Menampilkan hasil pencarian user dengan prefix \"%s\"...\n", username);
    Trie *prefixDictionary = Trie_findTrie(&globalUsernameDictionary, username);
    if (prefixDictionary == NULL) {
        printf("Tidak ada user dengan prefix \"%s\"\n", username);
    }
    else {
        outputAllEntry(prefixDictionary, 1);
    }
}

void searchPost(const char *postTitle)
{
    printf("Menampilkan hasil pencarian post dengan prefix \"%s\"...\n", postTitle);
    Trie *prefixDictionary = Trie_findTrie(&globalPostTitleDictionary, postTitle);
    if (prefixDictionary == NULL) {
        printf("Tidak ada post dengan prefix \"%s\"\n", postTitle);
    }
    else {
        outputAllEntry(prefixDictionary, 1);
    }
}

void searchSubgroddit(const char *subgrodditName)
{
    printf("Menampilkan hasil pencarian subgroddit dengan prefix \"%s\"...\n", subgrodditName);
    Trie *prefixDictionary = Trie_findTrie(&globalSubgrodditNameDictionary, subgrodditName);
    if (prefixDictionary == NULL) {
        printf("Tidak ada subgroddit dengan prefix \"%s\"\n", subgrodditName);
    }
    else {
        outputAllEntry(prefixDictionary, 1);
    }
}