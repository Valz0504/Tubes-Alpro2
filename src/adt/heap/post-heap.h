#ifndef POSTHEAP_H
#define POSTHEAP_H

#include "adt/boolean.h"
#include "core/post/post.h"

typedef enum PostOrder {
    LATEST = 1,
    NEWEST = -1
} PostOrder;

typedef struct PostHeap {
    Post *value;
    struct PostHeap *up;
    struct PostHeap *left;
    struct PostHeap *right;
    int size;
    PostOrder order;
} PostHeap;

PostHeap PostHeap_create();

void PostHeap_free(PostHeap *heap);

Post *PostHeap_top(PostHeap *heap);

int PostHeap_size(PostHeap *heap);

boolean PostHeap_isEmpty(PostHeap *heap);

void PostHeap_pop(PostHeap *heap);

void PostHeap_push(PostHeap *heap, Post *post);

#endif