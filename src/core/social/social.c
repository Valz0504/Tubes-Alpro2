#include "adt/graph/graph-social.h"
#include "adt/linked-list/linked-list-user.h"

GraphSocial graphSocial;

void follow(const char *currentUsername, const char *followedUsername)
{
    char *followerId = currentUsername;  // TODO: Harus diganti kalo ada list user global
    char *followedId = followedUsername; // TODO: Harus diganti kalo ada list user global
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
    char *followerId = currentUsername;  // TODO: Harus diganti kalo ada list user global
    char *followedId = followedUsername; // TODO: Harus diganti kalo ada list user global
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
    char *userId = username; // TODO: Harus diganti kalo ada list user global
    LinkedListStr *followerList = GraphSocial_getFollowers(&graphSocial, userId);
    LinkedListStrNode *node = followerList->front;
    printf("Pengikut %s:\n", username);
    int i = 1;
    while (node != NULL) {
        printf("%d. %s\n", i++, node->value);
    }
}

void following(const char *username)
{
    char *userId = username; // TODO: Harus diganti kalo ada list user global
    LinkedListStr *followingList = GraphSocial_getFollowings(&graphSocial, userId);
    LinkedListStrNode *node = followingList->front;
    printf("%s mengikuti:\n", username);
    int i = 1;
    while (node != NULL) {
        printf("%d. %s\n", i++, node->value);
    }
}