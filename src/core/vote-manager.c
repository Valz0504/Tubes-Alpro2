#include "vote-manager.h"

void upvotePost(LinkedListVoting *votes, int user_id, char *post_id, LinkedListVoting list, LinkedListUser users, LinkedListPost posts) {
    Post *p = LinkedListPost_findPointerById(posts, post_id);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cegah voting pada post sendiri
    if (strCompare(AuthorId(*p), changeIntUserToString(user_id)) == 0) {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote post ini
    int idx = LinkedListVoting_find(*votes, user_id, post_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVoting(user_id, "post", post_id, "upvote"));
        Upvotes(*p)++;
        increaseUserKarma(&users, AuthorId(*p), 1);
        printf("Anda berhasil memberikan upvote pada post [%s].\n", post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "upvote") == 0) {
        printf("Anda sudah memberikan upvote pada post [%s].\n", post_id);
    } else {
        Upvotes(*p)++;
        if (Downvotes(*p) > 0) Downvotes(*p)--;
        LinkedListVoting_update(votes, idx, "upvote");
        increaseUserKarma(&users, AuthorId(*p), 2); // +2: cancel -1 + tambah +1
        printf("Vote Anda pada post [%s] berhasil diubah menjadi upvote.\n", post_id);
    }
}

void downvotePost(LinkedListVoting *votes, int user_id, char *post_id, LinkedListVoting list, LinkedListUser users, LinkedListPost posts) {
    Post *p = LinkedListPost_findPointerById(posts, post_id);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cegah voting pada post sendiri
    if (strCompare(AuthorId(*p), changeIntUserToString(user_id)) == 0) {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote post ini
    int idx = LinkedListVoting_find(*votes, user_id, post_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVoting(user_id, "post", post_id, "downvote"));
        Downvotes(*p)++;
        decreaseUserKarma(&users, AuthorId(*p), 1);
        printf("Anda berhasil memberikan downvote pada post [%s].\n", post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "downvote") == 0) {
        printf("Anda sudah memberikan downvote pada post [%s].\n", post_id);
    } else {
        Downvotes(*p)++;
        if (Upvotes(*p) > 0) Upvotes(*p)--;
        LinkedListVoting_update(votes, idx, "downvote");
        decreaseUserKarma(&users, AuthorId(*p), 2); // -2: cancel +1 + tambah -1
        printf("Vote Anda pada post [%s] berhasil diubah menjadi downvote.\n", post_id);
    }
}

void undovotePost(LinkedListVoting *votes, int user_id, char *post_id, LinkedListVoting list, LinkedListUser users, LinkedListPost posts) {
    Post *p = LinkedListPost_findPointerById(posts, post_id);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cegah voting pada post sendiri
    if (strCompare(p->author_id, changeIntUserToString(user_id)) == 0) {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote post ini
    int idx = LinkedListVoting_find(*votes, user_id, post_id);
    if (idx == -1) {
        // Belum pernah vote
        printf("Anda belum memberikan vote pada post [%s].\n", post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "upvote") == 0) {
        Downvotes(*p)--;
        LinkedListVoting_remove(votes, idx);
        decreaseUserKarma(&users, AuthorId(*p), 1); // -2: cancel +1
        printf("Anda sudah membatalkan upvote pada post [%s].\n", post_id);
    } else {
        Downvotes(*p)--;
        LinkedListVoting_remove(votes, idx);
        increaseUserKarma(&users, AuthorId(*p), 1); // -2: cancel +1
        printf("Anda sudah membatalkan downvote pada post [%s].\n", post_id);
    }
}

char* changeIntUserToString(int userIntId){
    char *userIdStr = malloc(20);
    sprintf(userIdStr, "USER%03d", userIntId);
    return userIdStr;
}

void increaseUserKarma(LinkedListUser *users, const char* user_id, int delta) {
    int idx = LinkedListUser_findIndexById(*users, user_id);
    if (idx >= 0 && idx < LinkedListUser_length(*users)) {
        User *u = LinkedListUser_getElementPointer(*users, idx);
        karma(*u) += delta;
    }
}

void decreaseUserKarma(LinkedListUser *users, const char* user_id, int delta) {
    int idx = LinkedListUser_findIndexById(*users, user_id);
    if (idx >= 0 && idx < LinkedListUser_length(*users)) {
        User *u = LinkedListUser_getElementPointer(*users, idx);
        karma(*u) -= delta;
    }
}