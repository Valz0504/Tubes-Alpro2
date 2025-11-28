#include "core/social/social.h"
#include "adt/graph/graph-social.h"
#include "adt/linked-list/linked-list-int.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/mesin-abstrak/config.h"
#include "adt/trie/trie.h"

GraphSocial graphSocial;

void follow(const char *currentUsername, const char *followedUsername)
{
    const char *followerId = LinkedListUser_findPointerByUsername(globalListUser, currentUsername)->user_id;
    const char *followedId = LinkedListUser_findPointerByUsername(globalListUser, followedUsername)->user_id;
    Social social = createSocial(followerId, followedId);
    int index = LinkedListSocial_findIndex(graphSocial.socialList, social);
    if (index != -1) {
        printf("Anda sudah mengikuti %s.\n", followedUsername);
    }
    else {
        LinkedListSocial_pushBack(&graphSocial.socialList, social);
        printf("Anda berhasil mengikuti %s.\n", followedUsername);
    }
}

void unfollow(const char *currentUsername, const char *followedUsername)
{
    char *followerId = LinkedListUser_findPointerByUsername(globalListUser, currentUsername)->user_id;
    char *followedId = LinkedListUser_findPointerByUsername(globalListUser, followedUsername)->user_id;
    Social social = createSocial(followerId, followedId);
    int index = LinkedListSocial_findIndex(graphSocial.socialList, social);
    if (index == -1) {
        printf("Anda belum mengikuti %s.\n", followedUsername);
    }
    else {
        LinkedListSocial_remove(&graphSocial.socialList, index);
        printf("Anda berhasil berhenti mengikuti %s.\n", followedUsername);
    }
}

void followers(const char *username)
{
    char *userId = LinkedListUser_findPointerByUsername(globalListUser, username)->user_id;
    LinkedListStr *followerList = GraphSocial_getFollowers(&graphSocial, userId);
    LinkedListStrNode *node = followerList->front;
    printf("Pengikut %s:\n", username);
    int i = 1;
    while (node != NULL) {
        printf("%d. %s\n", i++, LinkedListUser_findPointerById(globalListUser, userId)->username);
    }
}

void following(const char *username)
{
    char *userId = LinkedListUser_findPointerByUsername(globalListUser, username)->user_id;
    LinkedListStr *followingList = GraphSocial_getFollowings(&graphSocial, userId);
    LinkedListStrNode *node = followingList->front;
    printf("%s mengikuti:\n", username);
    int i = 1;
    while (node != NULL) {
        printf("%d. %s\n", i++, LinkedListUser_findPointerById(globalListUser, userId)->username);
    }
}

void friendRecomendation(const char *username)
{
    const char *userID = LinkedListUser_findPointerByUsername(globalListUser, username)->user_id;
    LinkedListStr recomendedFriends = LinkedListStr_create();
    LinkedListInt mutualConnections = LinkedListInt_create();

    Trie checked = Trie_create();
    LinkedListStr *directFollowing = GraphSocial_getFollowings(&graphSocial, userID);

    LinkedListStr queue = LinkedListStr_create();
    LinkedListInt depthQueue = LinkedListInt_create();
    LinkedListStr_pushBack(&queue, userID);
    LinkedListInt_pushBack(&depthQueue, 0);
    while (!LinkedListStr_isEmpty(queue)) {
        char *friendID = LinkedListStr_front(queue);
        int depth = LinkedListInt_front(depthQueue);
        LinkedListStr_popFront(&queue);
        LinkedListInt_popFront(&depthQueue);

        if (depth > MAX_FRIEND_DEPTH) continue; // Sudah terlalu jauh
        if (Trie_isPresent(&checked, friendID)) continue;

        int index = LinkedListStr_findIndex(recomendedFriends, friendID);
        if (depth > 1) { // Tambahkan sebagai rekomendasi
            if (LinkedListStr_findIndex(*directFollowing, friendID) == -1) {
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
        }

        if (depth < MAX_FRIEND_DEPTH) {
            LinkedListStr userFollowers = *GraphSocial_getFollowers(&graphSocial, userID);
            LinkedListStr userFollowings = *GraphSocial_getFollowings(&graphSocial, userID);
            for (LinkedListStrNode *nextUserID = userFollowers.front; nextUserID != NULL; nextUserID = nextUserID->next) {
                if (!Trie_isPresent(&checked, nextUserID->value) && LinkedListStr_findIndex(userFollowings, nextUserID->value) != -1) { // Sudah saling follow
                    LinkedListStr_pushBack(&queue, nextUserID->value);
                    LinkedListInt_pushBack(&depthQueue, depth + 1);
                }
            }
        }
    }

    printf("Menampilkan rekomendasi teman untuk pengguna:\n\n");
    int i = 1;
    LinkedListStrNode *nodeUserID = recomendedFriends.front;
    LinkedListIntNode *nodeMutual = mutualConnections.front;
    while (nodeUserID != NULL && nodeMutual != NULL) {
        const char *nextUsername = LinkedListUser_findPointerById(globalListUser, nodeUserID->value)->username;
        if (nodeMutual->value == 1) {
            printf("%d. %s (%d mutual connection)\n", i, nextUsername, nodeMutual->value);
        }
        else {
            printf("%d. %s (%d mutual connections)\n", i, nextUsername, nodeMutual->value);
        }
        nodeUserID = nodeUserID->next;
        nodeMutual = nodeMutual->next;
        i++;
    }
}