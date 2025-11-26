#include "vote-manager.h"

void upvotePost(LinkedListVoting *votes, int user_id, char *post_id, LinkedListUser users, LinkedListPost posts) {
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
    int idx = LinkedListVoting_findPostTarget(*votes, user_id, "POST", post_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVotingPost(changeIntUserToString(user_id), post_id, "UPVOTE"));
        Upvotes(*p)++;
        increaseUserKarma(&users, AuthorId(*p), 1);
        printf("Anda berhasil memberikan upvote pada post [%s].\n", post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "UPVOTE") == 0) {
        printf("Anda sudah memberikan upvote pada post [%s].\n", post_id);
    } else {
        Upvotes(*p)++;
        if (Downvotes(*p) > 0) Downvotes(*p)--;
        LinkedListVoting_update(votes, idx, "UPVOTE");
        increaseUserKarma(&users, AuthorId(*p), 2); // +2: cancel -1 + tambah +1
        printf("Vote Anda pada post [%s] berhasil diubah menjadi upvote.\n", post_id);
    }
}

void downvotePost(LinkedListVoting *votes, int user_id, char *post_id, LinkedListUser users, LinkedListPost posts) {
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
    int idx = LinkedListVoting_findPostTarget(*votes, user_id, "POST", post_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVotingPost(changeIntUserToString(user_id), post_id, "DOWNVOTE"));
        Downvotes(*p)++;
        decreaseUserKarma(&users, AuthorId(*p), 1);
        printf("Anda berhasil memberikan downvote pada post [%s].\n", post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "DOWNVOTE") == 0) {
        printf("Anda sudah memberikan downvote pada post [%s].\n", post_id);
    } else {
        Downvotes(*p)++;
        if (Upvotes(*p) > 0) Upvotes(*p)--;
        LinkedListVoting_update(votes, idx, "DOWNVOTE");
        decreaseUserKarma(&users, AuthorId(*p), 2); // -2: cancel +1 + tambah -1
        printf("Vote Anda pada post [%s] berhasil diubah menjadi downvote.\n", post_id);
    }
}

void undovotePost(LinkedListVoting *votes, int user_id, char *post_id, LinkedListUser users, LinkedListPost posts) {
    Post *p = LinkedListPost_findPointerById(posts, post_id);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cari apakah user sudah pernah vote post ini
    int idx = LinkedListVoting_findPostTarget(*votes, user_id, "POST", post_id);
    if (idx == -1) {
        // Belum pernah vote
        printf("Anda belum memberikan vote pada post [%s].\n", post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "UPVOTE") == 0) {
        Upvotes(*p)--;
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

void upvoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser users, LinkedListPost posts, LinkedListComment comments){
    // Cek apakah post target ada
    Post *p = LinkedListPost_findPointerById(posts, post_id);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cek apakah comment target ada pada post tersebut
    TreeComment* target_comment = TreeComment_findTreeById(&Comments(*p), comment_id);
    if (target_comment == NULL){
        printf("Komentar dengan ID #%d tidak ditemukan pada post [%s]!\n", comment_id, post_id);
        return;
    }

    // Cegah voting pada komentar sendiri
    Comment *c = &target_comment->comment;

    Comment *db = LinkedListComment_findPointerById(comments, comment_id);
 
    if (strCompare(AuthorIdComment(*c), changeIntUserToString(user_id)) == 0) {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote komentar ini
    int idx = LinkedListVoting_findCommentTarget(*votes, user_id, "COMMENT", comment_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVotingComment(changeIntUserToString(user_id), comment_id, "UPVOTE"));
        printf("UpvotesComment dengan id: %d sebelum kenaikkan: %d\n", comment_id, UpvotesComment(*c));
        UpvotesComment(*c)++;
        UpvotesComment(*db)++;
        printf("UpvotesComment dengan id: %d setelah kenaikkan: %d\n", comment_id, UpvotesComment(*c));
        increaseUserKarma(&users, AuthorIdComment(*c), 1);
        printf("Anda berhasil memberikan upvote pada komentar #%d di post [%s].\n", comment_id, post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "UPVOTE") == 0) {
        printf("Anda sudah memberikan upvote pada komentar #%d di post [%s].\n", comment_id, post_id);
    } else {
        UpvotesComment(*c)++;
        UpvotesComment(*db)++;
        if (DownvotesComment(*c) > 0) DownvotesComment(*c)--;
        if (DownvotesComment(*db) > 0) DownvotesComment(*db)--;
        LinkedListVoting_update(votes, idx, "UPVOTE");
        increaseUserKarma(&users, AuthorIdComment(*c), 2); // +2: cancel -1 + tambah +1
        printf("Vote Anda pada komentar #%d di post [%s] berhasil diubah menjadi upvote.\n", comment_id, post_id);
    }

}

void downvoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser users, LinkedListPost posts, LinkedListComment comments){
    // Cek apakah post target ada
    Post *p = LinkedListPost_findPointerById(posts, post_id);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cek apakah comment target ada pada post tersebut
    TreeComment* target_comment = TreeComment_findTreeById(&Comments(*p), comment_id);
    if (target_comment == NULL){
        printf("Komentar dengan ID #%d tidak ditemukan pada post [%s]!\n", comment_id, post_id);
        return;
    }

    // Cegah voting pada komentar sendiri
    Comment *c = &target_comment->comment;

    Comment *db = LinkedListComment_findPointerById(comments, comment_id);

    if (strCompare(AuthorIdComment(*c), changeIntUserToString(user_id)) == 0) {
        printf("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote komentar ini
    int idx = LinkedListVoting_findCommentTarget(*votes, user_id, "COMMENT", comment_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVotingComment(changeIntUserToString(user_id), comment_id, "DOWNVOTE"));
        DownvotesComment(*c)++;
        DownvotesComment(*db)++;
        decreaseUserKarma(&users, AuthorIdComment(*c), 1);
        printf("Anda berhasil memberikan downvote pada komentar #%d di post [%s].\n", comment_id, post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "DOWNVOTE") == 0) {
        printf("Anda sudah memberikan downvote pada komentar #%d di post [%s].\n", comment_id, post_id);
    } else {
        DownvotesComment(*c)++;
        DownvotesComment(*db)++;
        if (UpvotesComment(*c) > 0) UpvotesComment(*c)--;
        if (UpvotesComment(*db) > 0) UpvotesComment(*db)--;
        LinkedListVoting_update(votes, idx, "DOWNVOTE");
        decreaseUserKarma(&users, AuthorIdComment(*c), 2); // +2: cancel -1 + tambah +1
        printf("Vote Anda pada komentar #%d di post [%s] berhasil diubah menjadi downvote.\n", comment_id, post_id);
    }
}
void undovoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser users, LinkedListPost posts, LinkedListComment comments){
    // Cek apakah post target ada
    Post *p = LinkedListPost_findPointerById(posts, post_id);
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cek apakah comment target ada pada post tersebut
    TreeComment* target_comment = TreeComment_findTreeById(&Comments(*p), comment_id);
    if (target_comment == NULL){
        printf("Komentar dengan ID #%d tidak ditemukan pada post [%s]!\n", comment_id, post_id);
        return;
    }    

    // Cari apakah user sudah pernah vote komentar ini
    Comment *c = &target_comment->comment;
    
    Comment *db = LinkedListComment_findPointerById(comments, comment_id);

    int idx = LinkedListVoting_findCommentTarget(*votes, user_id, "COMMENT", comment_id);
    if (idx == -1) {
        // Belum pernah vote
        printf("Anda belum memberikan vote pada komentar #%d di post [%s].\n", comment_id, post_id);
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "UPVOTE") == 0) {
        UpvotesComment(*c)--;
        UpvotesComment(*db)--;
        LinkedListVoting_remove(votes, idx);
        decreaseUserKarma(&users, AuthorIdComment(*c), 1); // -2: cancel +1
        printf("Anda sudah membatalkan upvote pada komentar #%d di post [%s].\n", comment_id, post_id);
    } else {
        DownvotesComment(*c)--;
        DownvotesComment(*db)--;
        LinkedListVoting_remove(votes, idx);
        increaseUserKarma(&users, AuthorIdComment(*c), 1); // -2: cancel +1
        printf("Anda sudah membatalkan downvote pada komentar #%d di post [%s].\n", comment_id, post_id);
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