#include "vote-manager.h"

void upvotePost(LinkedListVoting *votes, int user_id, char *post_id, LinkedListVoting list, LinkedListUser users, LinkedListPost posts) {
    Post *p = LinkedListPost_findPointerById(posts, post_id);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cegah voting pada post sendiri
    if (strcmp(p->author_id, changeIntUserToString(user_id)) == 0) {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote post ini
    int idx = LinkedListVoting_find(*votes, user_id, post_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVoting(user_id, "post", post_id, "upvote"));
        p->upvotes++;
        increaseUserKarma(&users, p->author_id, 1);
        printf("Anda berhasil memberikan upvote pada post [%s].\n", post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strcmp(LinkedListVoting_getElement(*votes, idx).vote_type, "upvote") == 0) {
        printf("Anda sudah memberikan upvote pada post [%s].\n", post_id);
    } else {
        p->upvotes++;
        if (p->downvotes > 0) p->downvotes--;
        LinkedListVoting_update(votes, idx, "upvote");
        increaseUserKarma(&users, p->author_id, 2); // +2: cancel -1 + tambah +1
        printf("Vote Anda pada post [%s] berhasil diubah menjadi upvote.\n", post_id);
    }
}

char* changeIntUserToString(int userIntId){
    char *userIdStr = malloc(20);
    sprintf(userIdStr, "USER%d", userIntId);
    return userIdStr;
}

void increaseUserKarma(LinkedListUser *users, const char* user_id, int delta) {
    int idx = LinkedListUser_findIndexById(*users, user_id);
    if (idx >= 0 && idx < LinkedListUser_length(*users)) {
        User *u = LinkedListUser_getElementPointer(*users, idx);
        karma(*u) += delta;
        LinkedListUser_setElement(*users, idx, *u);
    }
}