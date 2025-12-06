#include "adt/trie/trie.h"
#include "adt/boolean.h"
#include "adt/macro.h"
#include "utils/string/string.h"
#include <stdlib.h>

Trie Trie_create()
{
    Trie trie = {
        .value = {[0 ... MAX_LENGTH - 1] = 0},
        .caseSensitive = false,
        .next = {[0 ... TRIE_CHAR - 1] = NULL}};

    return trie;
}

void Trie_free(Trie *trie)
{
    trie->value[0] = '\0';
    for (int i = 0; i < TRIE_CHAR; i++) {
        if (trie->next[i] != NULL) {
            Trie_free(trie->next[i]);
            free(trie->next[i]);
            trie->next[i] = NULL;
        }
    }
}

void Trie_insert(Trie *trie, const char *str)
{
    int n = strLength(str);
    for (int i = 0; i < n; i++) {
        char c = str[i];
        if (!trie->caseSensitive) {
            if ('A' <= c && c <= 'Z') {
                c -= 'A' - 'a';
            }
        }
        if (trie->next[c - 32] == NULL) {
            trie->next[c - 32] = malloc(sizeof(Trie));
            *trie->next[c - 32] = Trie_create();
            trie->next[c - 32]->caseSensitive = trie->caseSensitive;
        }
        trie = trie->next[c - 32];
    }
    strNCopy(trie->value, str, MAX_LENGTH);
}

void Trie_remove(Trie *trie, const char *str)
{
    int n = strLength(str);
    for (int i = 0; i < n; i++) {
        if (trie == NULL) break;
        char c = str[i];
        if (!trie->caseSensitive) {
            if ('A' <= c && c <= 'Z') {
                c -= 'A' - 'a';
            }
        }
        if (trie->next[c - 32] == NULL) {
            trie->next[c - 32]->caseSensitive = trie->caseSensitive;
        }
        trie = trie->next[c - 32];
    }
    if (trie != NULL) {
        trie->value[0] = '\0';
    }
}

boolean Trie_isPresent(Trie *trie, const char *str)
{
    int n = strLength(str);
    for (int i = 0; i < n; i++) {
        if (trie == NULL) break;
        char c = str[i];
        if (!trie->caseSensitive) {
            if ('A' <= c && c <= 'Z') {
                c -= 'A' - 'a';
            }
        }
        if (trie->next[c - 32] == NULL) {
            trie->next[c - 32]->caseSensitive = trie->caseSensitive;
        }
        trie = trie->next[c - 32];
    }
    if (trie != NULL) {
        return trie->value[0] != '\0';
    }
    else {
        return false;
    }
}

Trie *Trie_findTrie(Trie *trie, const char *str)
{
    int n = strLength(str);
    for (int i = 0; i < n; i++) {
        if (trie == NULL) break;
        char c = str[i];
        if (!trie->caseSensitive) {
            if ('A' <= c && c <= 'Z') {
                c -= 'A' - 'a';
            }
        }
        if (trie->next[c - 32] == NULL) {
            trie->next[c - 32]->caseSensitive = trie->caseSensitive;
        }
        trie = trie->next[c - 32];
    }
    return trie;
}