#include "adt/heap/post-heap.h"
#include "adt/mesin-abstrak/config.h"
#include "core/feed/feed.h"

// TEST:
/*
LOAD; config1; LOGIN; kebinganteng; pass_kb_123; 
FOLLOW bob; 
FOLLOW drnefario;
FOLLOW minion_dave;
FOLLOW minion_veda;
FOLLOW minion_aved;
FOLLOW alice;
SHOW_FEED LATEST 5;
*/

void showFeed(const char *orderBy, int limit)
{
    if (strIsEmpty(activeUserId)) {
        printf("Anda belum login. Silakan login terlebih dahulu.\n\n");
        return;
    }

    PostOrder order;
    if (strCompare(orderBy, "LATEST") == 0) {
        order = LATEST;
    }
    else if (strCompare(orderBy, "NEWEST") == 0) {
        order = NEWEST;
    }
    else {
        printf("Tipe urutan tidak valid! Gunakan LATEST atau NEWEST.\n\n");
        return;
    }

    if (limit <= 0) {
        printf("Limit harus lebih dari nol.\n\n");
        return;
    }

    const char* activeUsername = LinkedListUser_findPointerById(globalListUser, activeUserId)->username;
    printf("=================================================\n");
    printf(" Feed: %s (sorted by %s)\n", activeUsername, orderBy);
    printf("=================================================\n");

    LinkedListStr *followingUserId = GraphSocial_getFollowings(globalGraphSocial, activeUserId);
    if (followingUserId == NULL || LinkedListStr_isEmpty(*followingUserId)) {
        printf("Feed kosong. Anda belum mengikuti siapa pun.\n\n");
        return;
    }
    PostHeap postHeap = PostHeap_create();
    postHeap.order = order;
    LinkedListStrNode* nodeUserId = followingUserId->front;
    while (nodeUserId != NULL) {
        LinkedListPostNode* nodePost = globalListPost.front;
        while (nodePost != NULL) {
            if (strCompare(nodePost->value.author_id, nodeUserId->value) == 0) {
                PostHeap_push(&postHeap, &nodePost->value);
            }
            nodePost = nodePost->next;
        }
        nodeUserId = nodeUserId->next;
    }
    int i = 1;
    while (!PostHeap_isEmpty(&postHeap) && i <= limit) {
        Post* topPost = PostHeap_top(&postHeap);
        PostHeap_pop(&postHeap);
        User* author = LinkedListUser_findPointerById(globalListUser, topPost->author_id);
        printf("%d. [%s] %s (%s) - oleh %s\n", i++, topPost->post_id, topPost->title, dateTimeToString(topPost->created_at), author->username);
    }
    PostHeap_free(&postHeap);

    if (i == 1) {
        printf("Belum ada post dari pengguna yang diikuti.\n");
    }
    printf("\n");
}