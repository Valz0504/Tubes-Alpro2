#include "core/badword/badword.h"
#include "utils/string/string.h"

// Fungsi untuk mengecek badword dan mengembalikan list badword yang terdeteksi
LinkedListStr detectBadword(const char* content) {
    LinkedListStr badwordList = LinkedListStr_create();
    Trie badwordSet = Trie_create();
    int n = strLength(content);
    TrieAhoCorasick* now = TrieAhoCorasick_first(&badwordDictionary);
    for (int i = 0; i < n; i++) {
        if (!('a' <= content[i] && content[i] <= 'z') && !('A' <= content[i] && content[i] <= 'Z')) {
            if (!strIsEmpty(now->kata) && !Trie_isPresent(&badwordSet, now->kata)) {
                LinkedListStr_pushBack(&badwordList, now->kata);
                Trie_insert(&badwordSet, now->kata);
            }
            now = TrieAhoCorasick_next(now, ' ');
        }
        else {
            now = TrieAhoCorasick_next(now, content[i]);
        }
    }
    if (!strIsEmpty(now->kata) && !Trie_isPresent(&badwordSet, now->kata)) {
        LinkedListStr_pushBack(&badwordList, now->kata);
        Trie_insert(&badwordSet, now->kata);
    }
    Trie_free(&badwordSet);
    return badwordList;
}