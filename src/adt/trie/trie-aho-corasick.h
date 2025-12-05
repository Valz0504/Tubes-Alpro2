#ifndef TRIEAHOCORASICK_H
#define TRIEAHOCORASICK_H

#include "adt/boolean.h"
#include "adt/macro.h"
#include "utils/string/string.h"
#include <stdlib.h>

#ifndef TRIE_CHAR
#define TRIE_CHAR 96
#endif

typedef struct TrieAhoCorasick {
    struct TrieAhoCorasick *next[TRIE_CHAR];
    struct TrieAhoCorasick *link;
    struct TrieAhoCorasick *parent;
    char huruf;
    char kata[MAX_LENGTH + 1];
    boolean caseSensitive;
} TrieAhoCorasick;

TrieAhoCorasick TrieAhoCorasick_create();

void TrieAhoCorasick_free(TrieAhoCorasick *trie);

void TrieAhoCorasick_insert(TrieAhoCorasick *trie, const char *str);

TrieAhoCorasick *TrieAhoCorasick_next(TrieAhoCorasick *now, char huruf);

TrieAhoCorasick *TrieAhoCorasick_link(TrieAhoCorasick *now);

TrieAhoCorasick *TrieAhoCorasick_first(TrieAhoCorasick *now);
#endif