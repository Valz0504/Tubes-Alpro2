#include "adt/heap/post-heap.h"
#include "adt/boolean.h"
#include "core/post/post.h"

PostHeap PostHeap_create()
{
    PostHeap heap;
    heap.value = NULL;
    heap.up = NULL;
    heap.left = NULL;
    heap.right = NULL;
    heap.size = 0;
    heap.order = NEWEST;
    return heap;
}

void PostHeap_free(PostHeap *heap)
{
    if (heap == NULL) return;
    PostHeap_free(heap->left);
    PostHeap_free(heap->right);
    heap->value = NULL;
    heap->up = NULL;
    heap->left = NULL;
    heap->right = NULL;
    heap->size = 0;
    heap->order = NEWEST;
}

Post *PostHeap_top(PostHeap *heap)
{
    return heap->value;
}

int PostHeap_size(PostHeap *heap)
{
    if (heap == NULL) return 0;
    return heap->size;
}

boolean PostHeap_isEmpty(PostHeap *heap)
{
    if (heap == NULL) return true;
    return heap->size == 0;
}

void PostHeap_pop(PostHeap *heap)
{
    if (heap->size <= 1) {
        heap->value = NULL;
        heap->size = 0;
        return;
    }

    PostHeap *node = heap;
    // Get the last node in heap
    while (PostHeap_size(node) > 1) {
        node->size--;

        int sizeLeft = PostHeap_size(node->left) + 1;
        int sizeRight = PostHeap_size(node->right) + 1;
        if ((sizeRight ^ (sizeRight & -sizeRight)) == 0 && sizeLeft != sizeRight) {
            node = node->left;
        }
        else {
            node = node->right;
        }
    }
    heap->value = node->value;
    if (node == node->up->left) {
        node->up->left = NULL;
    }
    else {
        node->up->right = NULL;
    }
    free(node);

    // Sort ulang
    node = heap;
    while (node->size > 1) {
        if (node->right == NULL || heap->order * compareDateTime(node->left->value->created_at, node->right->value->created_at) < 0) { // Komparasi di bagian sini
            if (heap->order * compareDateTime(node->left->value->created_at, node->value->created_at) < 0) {  
                Post *temp = node->left->value;
                node->left->value = node->value;
                node->value = temp;
                node = node->left;
            }
            else {
                break;
            }
        }
        else {
            if (heap->order * compareDateTime(node->right->value->created_at, node->value->created_at) < 0) { // Compare post
                Post *temp = node->right->value;
                node->right->value = node->value;
                node->value = temp;
                node = node->right;
            }
            else {
                break;
            }
        }
    }
}

void PostHeap_push(PostHeap *heap, Post *post)
{
    if (heap->size == 0) {
        heap->value = post;
        heap->size++;
        return;
    }

    PostHeap *node = heap;
    // Get the last node in heap
    while (PostHeap_size(node) > 2) {
        node->size++;

        int sizeLeft = PostHeap_size(node->left) + 1;
        int sizeRight = PostHeap_size(node->right) + 1;
        if ((sizeRight ^ (sizeRight & -sizeRight)) == 0 && sizeLeft != sizeRight << 1) {
            node = node->left;
        }
        else {
            node = node->right;
        }
        printf("%p\n", node);
    }
    node->size++;
    if (node->left == NULL) {
        node->left = malloc(sizeof(PostHeap));
        *node->left = PostHeap_create();
        node->left->value = post;
        node->left->up = node;
        node->left->size = 1;
        node = node->left;
    }
    else {
        node->right = malloc(sizeof(PostHeap));
        *node->right = PostHeap_create();
        node->right->value = post;
        node->right->up = node;
        node->right->size = 1;
        node = node->right;
    }

    // Sort ulang
    while (node->up != NULL) {
        if (heap->order * compareDateTime(node->value->created_at, node->up->value->created_at) < 0) { // Compare post
            Post *temp = node->up->value;
            node->up->value = node->value;
            node->value = temp;
            node = node->up;
        }
        else {
            break;
        }
    }
}
