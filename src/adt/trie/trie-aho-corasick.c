#include "adt/trie/trie-aho-corasick.h"
#include "adt/boolean.h"
#include "adt/macro.h"
#include "utils/string/string.h"
#include <stdlib.h>

TrieAhoCorasick TrieAhoCorasick_create()
{
    TrieAhoCorasick trie;
    trie.link = NULL;
    trie.parent = NULL;
    for (int i = 0; i < TRIE_CHAR; i++) {
        trie.next[i] = NULL;
    }
    trie.caseSensitive = false;
    trie.huruf = ' ';
    trie.kata[0] = '\0';
    return trie;
}

void TrieAhoCorasick_free(TrieAhoCorasick *trie)
{
    if (trie == NULL) return;

    trie->link = NULL;
    trie->caseSensitive = false;
    trie->huruf = ' ';
    trie->kata[0] = '\0';
    for (int i = 0; i < TRIE_CHAR; i++) {
        TrieAhoCorasick *child = trie->next[i];
        if (child != NULL && child->parent == trie) {
            TrieAhoCorasick_free(child);
            free(child);
        }
        trie->next[i] = NULL;
    }
    trie->parent = NULL;
}

void TrieAhoCorasick_insert(TrieAhoCorasick *trie, const char *str)
{
    int n = strLength(str);
    for (int i = -1; i < n; i++) {
        char c;
        if (i == -1) c = ' ';
        else c = str[i];
        if (!trie->caseSensitive) {
            if ('A' <= c && c <= 'Z') {
                c -= 'A' - 'a';
            }
        }
        if (trie->next[c - 32] == NULL) {
            trie->next[c - 32] = malloc(sizeof(TrieAhoCorasick));
            *trie->next[c - 32] = TrieAhoCorasick_create();
            trie->next[c - 32]->parent = trie;
            trie->next[c - 32]->huruf = c;
            trie->next[c - 32]->caseSensitive = trie->caseSensitive;
        }
        trie = trie->next[c - 32];
    }
    strNCopy(trie->kata, str, MAX_LENGTH);
}

TrieAhoCorasick *TrieAhoCorasick_link(TrieAhoCorasick *now)
{
    if (now->link == NULL) {
        if (now->parent == NULL) {
            now->link = now;
        }
        else if (now->parent->parent == NULL) {
            now->link = now->parent;
        }
        else {
            now->link = TrieAhoCorasick_next(TrieAhoCorasick_link(now->parent), now->huruf);
        }
    }
    return now->link;
}

TrieAhoCorasick *TrieAhoCorasick_next(TrieAhoCorasick *now, char huruf)
{
    char c = huruf;
    if (!now->caseSensitive) {
        if ('A' <= c && c <= 'Z') {
            c -= 'A' - 'a';
        }
    }
    if (now->next[c - 32] == NULL) {
        if (now->parent == NULL) {
            now->next[c - 32] = now;
        }
        else {
            now->next[c - 32] = TrieAhoCorasick_next(TrieAhoCorasick_link(now), huruf);
        }
    }
    return now->next[c - 32];
}

TrieAhoCorasick *TrieAhoCorasick_first(TrieAhoCorasick *now)
{
    return TrieAhoCorasick_next(now, ' ');
}
