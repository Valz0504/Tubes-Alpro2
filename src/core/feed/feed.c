#include "adt/heap/post-heap.h"
#include "adt/mesin-abstrak/config.h"
#include "core/feed/feed.h"
#include "utils/style/style.h"

static void printFeedBanner()
{
    Style_setTextColorRGB(255, 199, 95);
    Style_setBold(true);
    printf("              ('-.     ('-.  _ .-') _   \n");
    printf("            _(  OO)  _(  OO)( (  OO) )  \n");
    printf("   ,------.(,------.(,------.\\     .'_  \n");
    printf("('-| _.---' |  .---' |  .---',`'--..._) \n");
    printf("(OO|(_\\     |  |     |  |    |  |  \\  ' \n");
    printf("/  |  '--. (|  '--. (|  '--. |  |   ' | \n");
    printf("\\_)|  .--'  |  .--'  |  .--' |  |   / : \n");
    printf("  \\|  |_)   |  `---. |  `---.|  '--'  / \n");
    printf("   `--'     `------' `------'`-------'  \n");
    Style_resetStyle();
    printf("\n");
}

void showFeed(const char *orderBy, int limit)
{
    if (strIsEmpty(activeUserId)) {
        Style_setTextColor(RedBright);
        printf("Anda belum login. Silakan login terlebih dahulu.\n\n");
        Style_resetStyle();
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
        Style_setTextColor(RedBright);
        printf("Tipe urutan tidak valid! Gunakan LATEST atau NEWEST.\n\n");
        Style_resetStyle();
        return;
    }

    if (limit <= 0) {
        Style_setTextColor(RedBright);
        printf("Limit harus lebih dari nol.\n\n");
        Style_resetStyle();
        return;
    }

    const char* activeUsername = LinkedListUser_findPointerById(globalListUser, activeUserId)->username;
    printFeedBanner();

    Style_setTextColor(YellowBright);
    printf("=================================================\n");
    Style_setTextColor(CyanBright);
    printf(" Feed: %s (sorted by %s)\n", activeUsername, orderBy);
    Style_setTextColor(YellowBright);
    printf("=================================================\n");
    Style_resetStyle();

    LinkedListStr *followingUserId = GraphSocial_getFollowings(globalGraphSocial, activeUserId);
    if (followingUserId == NULL || LinkedListStr_isEmpty(*followingUserId)) {
        Style_setTextColor(YellowBright);
        printf("Feed kosong. Anda belum mengikuti siapa pun.\n\n");
        Style_resetStyle();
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
        Style_setTextColor(GreenBright);
        printf("%d. ", i++);
        Style_setTextColor(CyanBright);
        printf("[%s] %s", topPost->post_id, topPost->title);
        Style_setTextColor(YellowBright);
        printf(" (%s)", dateTimeToString(topPost->created_at));
        Style_setTextColor(MagentaBright);
        printf(" - oleh %s\n", author->username);
        Style_resetStyle();
    }
    PostHeap_free(&postHeap);

    if (i == 1) {
        Style_setTextColor(YellowBright);
        printf("Belum ada post dari pengguna yang diikuti.\n");
        Style_resetStyle();
    }
    printf("\n");
}
