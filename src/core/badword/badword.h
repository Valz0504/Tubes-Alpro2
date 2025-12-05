#ifndef BADWORD_H
#define BADWORD_H

#include "adt/mesin-abstrak/config.h"
#include "adt/trie/trie-aho-corasick.h"
#include "adt/trie/trie.h"

// Fungsi untuk mengecek badword dan mengembalikan list badword yang terdeteksi
LinkedListStr detectBadword(const char* content);

#endif