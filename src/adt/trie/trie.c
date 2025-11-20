#ifndef TRIE_H
#define TIRE_H

#include "adt/trie/trie.h"
#include "adt/boolean.h"
#include "adt/macro.h"
#include "utils/string/string.h"
#include <stdlib.h>

Trie Trie_create()
{
    Trie trie = {
        .value = {[0 ... MAX_LENGTH - 1] = 0},
        .next = {[0 ... TRIE_CHAR - 1] = NULL}};

    return trie;
}

void Trie_free(Trie *trie)
{
    trie->value[0] = '\0';
    for (int i = 0; i < TRIE_CHAR; i++) {
        Trie_free(trie->next[i]);
        free(trie->next[i]);
        trie->next[i] = NULL;
    }
}

void Trie_insert(Trie *trie, char *str)
{
    int n = strLength(str);
    for (int i = 0; i < n; i++) {
        if (trie->next[str[i] - 32] == NULL) {
            trie->next[str[i] - 32] = malloc(sizeof(Trie));
            *trie->next[str[i] - 32] = Trie_create();
        }
        trie = trie->next[str[i] - 32];
    }
    strcpy(trie->value, str);
}

void Trie_remove(Trie *trie, char *str)
{
    int n = strLength(str);
    for (int i = 0; i < n; i++) {
        if (trie == NULL) break;
        trie = trie->next[str[i] - 32];
    }
    if (trie != NULL) {
        trie->value[0] = '\0';
    }
}

boolean Trie_isPresent(Trie *trie, char *str)
{
    int n = strLength(str);
    for (int i = 0; i < n; i++) {
        if (trie == NULL) break;
        trie = trie->next[str[i] - 32];
    }
    if (trie != NULL) {
        return trie->value[0] != '\0';
    }
    else {
        return false;
    }
}

Trie *Trie_findTrie(Trie *trie, char *str)
{
    int n = strLength(str);
    for (int i = 0; i < n; i++) {
        if (trie == NULL) break;
        trie = trie->next[str[i] - 32];
    }
    return trie;
}

#endif