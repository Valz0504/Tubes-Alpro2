#ifndef TRIELISTSTR_H
#define TRIELISTSTR_H

#include "adt/boolean.h"
#include "adt/linked-list/linked-list-str.h"
#include "adt/macro.h"

#ifndef TRIE_CHAR
#define TRIE_CHAR 96
#endif

typedef struct TrieListStr {
    LinkedListStr *value;
    boolean caseSensitive;
    struct TrieListStr *next[TRIE_CHAR];
} TrieListStr;

/**
 * Create a new trie
 *
 * @return new trie
 */
TrieListStr TrieListStr_create();

/**
 * Deallocate trie and emptying the value
 */
void TrieListStr_free(TrieListStr *trie);

/**
 * Insert a string to the trie
 */
void TrieListStr_insert(TrieListStr *trie, const char *str);

/**
 * Remove a string in the trie
 */
void TrieListStr_remove(TrieListStr *trie, const char *str);

/**
 * Check if a string is in the trie
 */
boolean TrieListStr_isPresent(TrieListStr *trie, const char *str);

/**
 * Get pointer to a trie with corresponding key
 */
TrieListStr *TrieListStr_findTrie(TrieListStr *trie, const char *str);

/**
 * Get pointer to a value with corresponding key
 */
LinkedListStr *TrieListStr_findValue(TrieListStr *trie, const char *str);

#endif