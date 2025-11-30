#ifndef TRIE_H
#define TRIE_H

#include "adt/boolean.h"
#include "adt/macro.h"

#ifndef TRIE_CHAR
#define TRIE_CHAR 96
#endif

typedef struct Trie {
    char value[MAX_LENGTH + 1];
    boolean caseSensitive;
    struct Trie *next[TRIE_CHAR];
} Trie;

/**
 * Create a new trie
 *
 * @return new trie
 */
Trie Trie_create();

/**
 * Deallocate trie and emptying the value
 */
void Trie_free(Trie *trie);

/**
 * Insert a string to the trie
 */
void Trie_insert(Trie *trie, const char *str);

/**
 * Remove a string in the trie
 */
void Trie_remove(Trie *trie, const char *str);

/**
 * Check if a string is in the trie
 */
boolean Trie_isPresent(Trie *trie, const char *str);

/**
 * Get pointer to a trie with corresponding key
 */
Trie *Trie_findTrie(Trie *trie, const char *str);

#endif
