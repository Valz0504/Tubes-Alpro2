#include "adt/trie/trie-list-str.h"
#include "adt/boolean.h"
#include "adt/macro.h"
#include "utils/string/string.h"
#include <stdlib.h>
#include <stdio.h>

TrieListStr TrieListStr_create()
{
    TrieListStr trie = {
        .value = NULL,
        .caseSensitive = true,
        .next = {[0 ... TRIE_CHAR - 1] = NULL}};

    return trie;
}

void TrieListStr_free(TrieListStr *trie)
{
    if (trie == NULL) return;

    if (trie->value != NULL) {
        LinkedListStr_free(trie->value);
        free(trie->value);
        trie->value = NULL;
    }

    for (int i = 0; i < TRIE_CHAR; i++) {
        if (trie->next[i] != NULL) {
            TrieListStr_free(trie->next[i]);
            free(trie->next[i]);
            trie->next[i] = NULL;
        }
    }
}

void TrieListStr_insert(TrieListStr *trie, const char *str)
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
            trie->next[c - 32] = malloc(sizeof(TrieListStr));
            *trie->next[c - 32] = TrieListStr_create();
        }
        trie = trie->next[c - 32];
    }
    if (trie->value == NULL) {
        trie->value = malloc(sizeof(LinkedListStr));
        *trie->value = LinkedListStr_create();
    }
}

void TrieListStr_remove(TrieListStr *trie, const char *str)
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
        trie = trie->next[c - 32];
    }
    if (trie != NULL) {
        LinkedListStr_free(trie->value);
        free(trie->value);
        trie->value = NULL;
    }
}

boolean TrieListStr_isPresent(TrieListStr *trie, const char *str)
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
        trie = trie->next[c - 32];
    }
    if (trie != NULL) {
        return trie->value != NULL;
    }
    else {
        return false;
    }
}

TrieListStr *TrieListStr_findTrie(TrieListStr *trie, const char *str)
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
        trie = trie->next[c - 32];
    }
    return trie;
}

LinkedListStr *TrieListStr_findValue(TrieListStr *trie, const char *str)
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
        trie = trie->next[c - 32];
    }
    if (trie == NULL) return NULL;
    else return trie->value;
}
