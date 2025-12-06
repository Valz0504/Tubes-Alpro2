#include "core/social/social.h"
#include "adt/graph/graph-social.h"
#include "adt/linked-list/linked-list-int.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/mesin-abstrak/config.h"
#include "adt/trie/trie.h"
#include "utils/style/style.h"

static void printSocialBanner()
{
    Style_setTextColor(Blue);
    Style_setBold(true);
    printf("  .-')                                      ('-.               \n");
    printf(" ( OO ).                                   ( OO ).-.           \n");
    printf("(_)---\\_) .-'),-----.    .-----.  ,-.-')   / . --. / ,--.      \n");
    printf("/    _ | ( OO'  .-.  '  '  .--./  |  |OO)  | \\\\-.  \\  |  |.-')  \n");
    printf("\\  :` `. /   |  | |  |  |  |('-.  |  |  \\.-'-'  |  | |  | OO ) \n");
    printf(" '..`''.)\\_) |  |\\|  | /_) |OO  ) |  |(_/ \\| |_.'  | |  |`-' | \n");
    printf(".-._)   \\  \\ |  | |  | ||  |`-'| ,|  |_.'  |  .-.  |(|  '---.' \n");
    printf("\\       /   `'  '-'  '(_'  '--'\\(_|  |     |  | |  | |      |  \n");
    printf(" `-----'      `-----'    `-----'  `--'     `--' `--' `------'  \n");
    Style_resetStyle();
    printf("\n");
}

static void printError(const char *msg)
{
    Style_setTextColor(RedBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printInfo(const char *msg)
{
    Style_setTextColor(CyanBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printSuccess(const char *msg)
{
    Style_setTextColor(GreenBright);
    printf("%s", msg);
    Style_resetStyle();
}

void follow(const char *username)
{
    if (strIsEmpty(activeUserId)) {
        Style_setTextColor(RedBright);
        printf("Anda belum login. Silakan login terlebih dahulu.\n");
        Style_resetStyle();
        return;
    }
    
    printSocialBanner();
    User *followedUser = LinkedListUser_findPointerByUsername(globalListUser, username);
    if (followedUser == NULL) {
        printError("Tidak ada pengguna dengan username ");
        Style_setTextColor(CyanBright);
        printf("%s\n\n", username);
        Style_resetStyle();
        return;
    }

    const char *followerId = activeUserId;
    const char *followedId = followedUser->user_id;
    if (strCompare(followerId, followedId) == 0) {
        printError("Tidak bisa follow ke diri sendiri.\n\n");
        return;
    }

    Social social = createSocial(followerId, followedId);
    if (GraphSocial_hasEdge(globalGraphSocial, social)) {
        printInfo("Anda sudah mengikuti ");
        Style_setTextColor(CyanBright);
        printf("%s.\n\n", username);
        Style_resetStyle();
    }
    else {
        GraphSocial_addEdge(&globalGraphSocial, social);
        printSuccess("Anda berhasil mengikuti ");
        Style_setTextColor(CyanBright);
        printf("%s.\n\n", username);
        Style_resetStyle();
    }
}

void unfollow(const char *username)
{
    if (strIsEmpty(activeUserId)) {
        Style_setTextColor(RedBright);
        printf("Anda belum login. Silakan login terlebih dahulu.\n");
        Style_resetStyle();
        return;
    }
    
    printSocialBanner();
    User *followedUser = LinkedListUser_findPointerByUsername(globalListUser, username);
    if (followedUser == NULL) {
        printError("Tidak ada pengguna dengan username ");
        Style_setTextColor(CyanBright);
        printf("%s\n\n", username);
        Style_resetStyle();
        return;
    }

    const char *followerId = activeUserId;
    const char *followedId = followedUser->user_id;
    if (strCompare(followerId, followedId) == 0) {
        printError("Tidak bisa unfollow ke diri sendiri.\n\n");
        return;
    }

    Social social = createSocial(followerId, followedId);
    if (!GraphSocial_hasEdge(globalGraphSocial, social)) {
        printInfo("Anda belum mengikuti ");
        Style_setTextColor(CyanBright);
        printf("%s.\n\n", username);
        Style_resetStyle();
    }
    else {
        GraphSocial_removeEdge(&globalGraphSocial, social);
        printSuccess("Anda berhasil berhenti mengikuti ");
        Style_setTextColor(CyanBright);
        printf("%s.\n\n", username);
        Style_resetStyle();
    }
}

void followers(const char *username)
{
    printSocialBanner();
    User *user = LinkedListUser_findPointerByUsername(globalListUser, username);
    if (user == NULL) {
        printError("Tidak ada pengguna dengan username ");
        Style_setTextColor(CyanBright);
        printf("%s\n\n", username);
        Style_resetStyle();
        return;
    }

    const char *userId = user->user_id;
    LinkedListStr *followerList = GraphSocial_getFollowers(globalGraphSocial, userId);
    if (followerList == NULL || LinkedListStr_isEmpty(*followerList)) {
        printInfo("");
        Style_setTextColor(CyanBright);
        printf("%s", username);
        Style_setTextColor(YellowBright);
        printf(" tidak memiliki pengikut.\n\n");
        Style_resetStyle();
        return;
    }

    LinkedListStrNode *node = followerList->front;
    if (node == NULL) {
        printf("%s tidak memiliki pengikut.\n\n", username);
        return;
    }

    Style_setTextColor(YellowBright);
    printf("Pengikut ");
    Style_setTextColor(CyanBright);
    printf("%s:\n", username);
    Style_resetStyle();
    int i = 1;
    while (node != NULL) {
        const char *followerName = LinkedListUser_findPointerById(globalListUser, node->value)->username;
        Style_setTextColor(GreenBright);
        printf("%d. ", i++);
        Style_setTextColor(CyanBright);
        printf("%s\n", followerName);
        Style_resetStyle();
        node = node->next;
    }
    printf("\n");
}

void following(const char *username)
{
    printSocialBanner();
    User *user = LinkedListUser_findPointerByUsername(globalListUser, username);
    if (user == NULL) {
        printError("Tidak ada pengguna dengan username ");
        Style_setTextColor(CyanBright);
        printf("%s\n\n", username);
        Style_resetStyle();
        return;
    }

    const char *userId = user->user_id;
    LinkedListStr *followingList = GraphSocial_getFollowings(globalGraphSocial, userId);
    if (followingList == NULL || LinkedListStr_isEmpty(*followingList)) {
        Style_setTextColor(CyanBright);
        printf("%s", username);
        Style_setTextColor(YellowBright);
        printf(" tidak mengikuti siapa pun.\n\n");
        Style_resetStyle();
        return;
    }

    LinkedListStrNode *node = followingList->front;
    if (node == NULL) {
        Style_setTextColor(CyanBright);
        printf("%s", username);
        Style_setTextColor(YellowBright);
        printf(" tidak mengikuti siapa pun.\n\n");
        Style_resetStyle();
        return;
    }

    Style_setTextColor(CyanBright);
    printf("%s", username);
    Style_setTextColor(YellowBright);
    printf(" mengikuti:\n");
    Style_resetStyle();
    int i = 1;
    while (node != NULL) {
        User *followingUser = LinkedListUser_findPointerById(globalListUser, node->value);
        const char *followingName = (followingUser != NULL) ? followingUser->username : node->value;
        Style_setTextColor(GreenBright);
        printf("%d. ", i++);
        Style_setTextColor(CyanBright);
        printf("%s\n", followingName);
        Style_resetStyle();
        node = node->next;
    }
    printf("\n");
}

void friendRecommendation()
{
    if (strIsEmpty(activeUserId)) {
        Style_setTextColor(RedBright);
        printf("Anda belum login. Silakan login terlebih dahulu.\n");
        Style_resetStyle();
        return;
    }
    
    printSocialBanner();
    LinkedListStr recomendedFriends = LinkedListStr_create();
    LinkedListInt mutualConnections = LinkedListInt_create();

    Trie checked = Trie_create();
    LinkedListStr *directFollowing = GraphSocial_getFollowings(globalGraphSocial, activeUserId);

    LinkedListStr queue = LinkedListStr_create();
    LinkedListStr prevQueue = LinkedListStr_create();
    LinkedListInt depthQueue = LinkedListInt_create();
    LinkedListStr_pushBack(&queue, activeUserId);
    LinkedListStr_pushBack(&prevQueue, activeUserId);
    LinkedListInt_pushBack(&depthQueue, 0);
    while (!LinkedListStr_isEmpty(queue)) {
        const char *friendID = LinkedListStr_front(queue);
        const char *prevID = LinkedListStr_front(prevQueue);
        int depth = LinkedListInt_front(depthQueue);

        if (depth > MAX_FRIEND_DEPTH) {
            LinkedListStr_popFront(&queue);
            LinkedListStr_popFront(&prevQueue);
            LinkedListInt_popFront(&depthQueue);
            continue;
        }

        int index = LinkedListStr_findIndex(recomendedFriends, friendID);
        if (strCompare(activeUserId, friendID) != 0 && LinkedListStr_findIndex(*directFollowing, friendID) == -1) {
            if (index == -1) {
                // Tambahkan rekomendasi baru
                LinkedListStr_pushBack(&recomendedFriends, friendID);
                LinkedListInt_pushBack(&mutualConnections, 1);
            }
            else {
                // Tambahkan mutual connectionnya
                LinkedListInt_setElement(mutualConnections, index, LinkedListInt_getElement(mutualConnections, index) + 1);
            }
        }

        if (Trie_isPresent(&checked, friendID)) {
            LinkedListStr_popFront(&queue);
            LinkedListStr_popFront(&prevQueue);
            LinkedListInt_popFront(&depthQueue);
            continue;
        }

        Trie_insert(&checked, friendID);

        if (depth < MAX_FRIEND_DEPTH) {
            LinkedListStr *userFollowers = GraphSocial_getFollowers(globalGraphSocial, friendID);
            LinkedListStr *userFollowings = GraphSocial_getFollowings(globalGraphSocial, friendID);
            if (userFollowers != NULL && userFollowings != NULL) {
                for (LinkedListStrNode *nextUserID = userFollowers->front; nextUserID != NULL; nextUserID = nextUserID->next) {
                    if (strCompare(nextUserID->value, prevID) != 0 && LinkedListStr_findIndex(*userFollowings, nextUserID->value) != -1) { // Sudah saling follow
                        LinkedListStr_pushBack(&queue, nextUserID->value);
                        LinkedListStr_pushBack(&prevQueue, friendID);
                        LinkedListInt_pushBack(&depthQueue, depth + 1);
                    }
                }
            }
        }

        LinkedListStr_popFront(&queue);
        LinkedListStr_popFront(&prevQueue);
        LinkedListInt_popFront(&depthQueue);
    }

    Style_setTextColor(YellowBright);
    printf("Menampilkan rekomendasi teman untuk pengguna:\n");
    Style_resetStyle();
    int i = 1;
    LinkedListStrNode *nodeUserID = recomendedFriends.front;
    LinkedListIntNode *nodeMutual = mutualConnections.front;
    while (nodeUserID != NULL && nodeMutual != NULL) {
        const char *nextUsername = LinkedListUser_findPointerById(globalListUser, nodeUserID->value)->username;
        if (nodeMutual->value == 1) {
            Style_setTextColor(GreenBright);
            printf("%d. ", i);
            Style_setTextColor(CyanBright);
            printf("%s ", nextUsername);
            Style_setTextColor(MagentaBright);
            printf("(%d mutual connection)\n", nodeMutual->value);
            Style_resetStyle();
        }
        else {
            Style_setTextColor(GreenBright);
            printf("%d. ", i);
            Style_setTextColor(CyanBright);
            printf("%s ", nextUsername);
            Style_setTextColor(MagentaBright);
            printf("(%d mutual connections)\n", nodeMutual->value);
            Style_resetStyle();
        }
        nodeUserID = nodeUserID->next;
        nodeMutual = nodeMutual->next;
        i++;
    }
    if (i == 1) {
        Style_setTextColor(YellowBright);
        printf("Belum ada rekomendasi teman.\n");
        Style_resetStyle();
    }
    printf("\n");

    LinkedListStr_free(&recomendedFriends);
    LinkedListInt_free(&mutualConnections);
    Trie_free(&checked);
}
