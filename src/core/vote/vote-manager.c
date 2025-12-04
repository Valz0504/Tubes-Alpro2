#include "vote-manager.h"
#include "utils/style/style.h"

static void printVoteBanner()
{
    Style_setTextColorRGB(255, 199, 95);
    Style_setBold(true);
    printf("      (`-.                 .-') _     ('-.   \n");
    printf("    _(OO  )_              (  OO) )  _(  OO)  \n");
    printf(",--(_/   ,. \\ .-'),-----. /     '._(,------. \n");
    printf("\\   \\   /(__/( OO'  .-.  '|'--...__)|  .---' \n");
    printf(" \\   \\ /   / /   |  | |  |'--.  .--'|  |     \n");
    printf("  \\   '   /, \\_) |  |\\|  |   |  |  (|  '--.  \n");
    printf("   \\     /__)  \\ |  | |  |   |  |   |  .--'  \n");
    printf("    \\   /       `'  '-'  '   |  |   |  `---. \n");
    printf("     `-'          `-----'    `--'   `------' \n");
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

void upvotePost(LinkedListVoting *votes, int user_id, const char *post_id, LinkedListUser* users, LinkedListPost *posts) {
    printVoteBanner();
    Post *p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL) {
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        return;
    }

    // Cegah voting pada post sendiri
    char buf[10];
    changeIntegerUserToString(user_id, buf);
    if (strCompare(AuthorId(*p), buf) == 0) {
        printError("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote post ini
    int idx = LinkedListVoting_findPostTarget(*votes, user_id, "POST", post_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVotingPost(buf, post_id, "UPVOTE"));
        Upvotes(*p)++;
        increaseUserKarma(users, AuthorId(*p), 1);
        printSuccess("Anda berhasil memberikan upvote pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "UPVOTE") == 0) {
        printInfo("Anda sudah memberikan upvote pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
    } else {
        Upvotes(*p)++;
        if (Downvotes(*p) > 0) Downvotes(*p)--;
        LinkedListVoting_update(votes, idx, "UPVOTE");
        increaseUserKarma(users, AuthorId(*p), 2); // +2: cancel -1 + tambah +1
        printSuccess("Vote Anda pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s]", post_id);
        Style_setTextColor(GreenBright);
        printf(" berhasil diubah menjadi upvote.\n");
        Style_resetStyle();
    }
}

void downvotePost(LinkedListVoting *votes, int user_id, const char *post_id, LinkedListUser* users, LinkedListPost *posts) {
    printVoteBanner();
    Post *p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL) {
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        return;
    }

    // Cegah voting pada post sendiri
    char buf[10];
    changeIntegerUserToString(user_id, buf);
    if (strCompare(AuthorId(*p), buf) == 0) {
        printError("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote post ini
    int idx = LinkedListVoting_findPostTarget(*votes, user_id, "POST", post_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVotingPost(buf, post_id, "DOWNVOTE"));
        Downvotes(*p)++;
        decreaseUserKarma(users, AuthorId(*p), 1);
        printSuccess("Anda berhasil memberikan downvote pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "DOWNVOTE") == 0) {
        printInfo("Anda sudah memberikan downvote pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
    } else {
        Downvotes(*p)++;
        if (Upvotes(*p) > 0) Upvotes(*p)--;
        LinkedListVoting_update(votes, idx, "DOWNVOTE");
        decreaseUserKarma(users, AuthorId(*p), 2); // -2: cancel +1 + tambah -1
        printSuccess("Vote Anda pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s]", post_id);
        Style_setTextColor(GreenBright);
        printf(" berhasil diubah menjadi downvote.\n");
        Style_resetStyle();
    }
}

void undovotePost(LinkedListVoting *votes, int user_id, const char *post_id, LinkedListUser* users, LinkedListPost *posts) {
    printVoteBanner();
    Post *p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL) {
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        return;
    }

    // Cari apakah user sudah pernah vote post ini
    int idx = LinkedListVoting_findPostTarget(*votes, user_id, "POST", post_id);
    if (idx == -1) {
        // Belum pernah vote
        printInfo("Anda belum memberikan vote pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "UPVOTE") == 0) {
        Upvotes(*p)--;
        LinkedListVoting_remove(votes, idx);
        decreaseUserKarma(users, AuthorId(*p), 1); // -2: cancel +1
        printSuccess("Anda sudah membatalkan upvote pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
    } else {
        Downvotes(*p)--;
        LinkedListVoting_remove(votes, idx);
        increaseUserKarma(users, AuthorId(*p), 1); // -2: cancel +1
        printSuccess("Anda sudah membatalkan downvote pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
    }
}

void upvoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser* users, LinkedListPost *posts){
    printVoteBanner();
    // Cek apakah post target ada
    Post *p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL) {
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        return;
    }

    // Cek apakah comment target ada pada post tersebut
    TreeComment* target_comment = TreeComment_findTreeById(&Comments(*p), comment_id);
    if (target_comment == NULL){
        printError("Komentar dengan ID #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s]!\n", post_id);
        Style_resetStyle();
        return;
    }

    // Cegah voting pada komentar sendiri
    Comment *c = &target_comment->comment; 
    char buf[10];
    changeIntegerUserToString(user_id, buf);
    if (strCompare(AuthorIdComment(*c), buf) == 0) {
        printError("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote komentar ini
    int idx = LinkedListVoting_findCommentTarget(*votes, user_id, "COMMENT", comment_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVotingComment(buf, comment_id, "UPVOTE"));
        UpvotesComment(*c)++;
        increaseUserKarma(users, AuthorIdComment(*c), 1);
        printSuccess("Anda berhasil memberikan upvote pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(GreenBright);
        printf(" di post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "UPVOTE") == 0) {
        printInfo("Anda sudah memberikan upvote pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(CyanBright);
        printf(" di post [%s].\n", post_id);
        Style_resetStyle();
    } else {
        UpvotesComment(*c)++;
        if (DownvotesComment(*c) > 0) DownvotesComment(*c)--;
        LinkedListVoting_update(votes, idx, "UPVOTE");
        increaseUserKarma(users, AuthorIdComment(*c), 2);
        printSuccess("Vote Anda pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(GreenBright);
        printf(" di post ");
        Style_setTextColor(CyanBright);
        printf("[%s] berhasil diubah menjadi upvote.\n", post_id);
        Style_resetStyle();
    }

}

void downvoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser* users, LinkedListPost *posts){
    printVoteBanner();
    // Cek apakah post target ada
    Post *p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL) {
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        return;
    }

    // Cek apakah comment target ada pada post tersebut
    TreeComment* target_comment = TreeComment_findTreeById(&Comments(*p), comment_id);
    if (target_comment == NULL){
        printError("Komentar dengan ID #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s]!\n", post_id);
        Style_resetStyle();
        return;
    }

    // Cegah voting pada komentar sendiri
    Comment *c = &target_comment->comment;
    char buf[10];
    changeIntegerUserToString(user_id, buf);
    if (strCompare(AuthorIdComment(*c), buf) == 0) {
        printError("Anda tidak dapat memberikan vote pada komentar Anda sendiri!\n");
        return;
    }

    // Cari apakah user sudah pernah vote komentar ini
    int idx = LinkedListVoting_findCommentTarget(*votes, user_id, "COMMENT", comment_id);
    if (idx == -1) {
        // Belum pernah vote
        LinkedListVoting_pushBack(votes, createVotingComment(buf, comment_id, "DOWNVOTE"));
        DownvotesComment(*c)++;
        decreaseUserKarma(users, AuthorIdComment(*c), 1);
        printSuccess("Anda berhasil memberikan downvote pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(GreenBright);
        printf(" di post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "DOWNVOTE") == 0) {
        printInfo("Anda sudah memberikan downvote pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(CyanBright);
        printf(" di post [%s].\n", post_id);
        Style_resetStyle();
    } else {
        UpvotesComment(*c)++;
        if (DownvotesComment(*c) > 0) DownvotesComment(*c)--;
        LinkedListVoting_update(votes, idx, "DOWNVOTE");
        decreaseUserKarma(users, AuthorIdComment(*c), 2); 
        printSuccess("Vote Anda pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(GreenBright);
        printf(" di post ");
        Style_setTextColor(CyanBright);
        printf("[%s] berhasil diubah menjadi downvote.\n", post_id);
        Style_resetStyle();
    }
}
void undovoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser* users, LinkedListPost *posts){
    printVoteBanner();
    // Cek apakah post target ada
    Post *p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL) {
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        return;
    }

    // Cek apakah comment target ada pada post tersebut
    TreeComment* target_comment = TreeComment_findTreeById(&Comments(*p), comment_id);
    if (target_comment == NULL){
        printError("Komentar dengan ID #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan pada post ");
        Style_setTextColor(CyanBright);
        printf("[%s]!\n", post_id);
        Style_resetStyle();
        return;
    }    

    // Cari apakah user sudah pernah vote komentar ini
    Comment *c = &target_comment->comment;
    int idx = LinkedListVoting_findCommentTarget(*votes, user_id, "COMMENT", comment_id);
    if (idx == -1) {
        // Belum pernah vote
        printInfo("Anda belum memberikan vote pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(CyanBright);
        printf(" di post [%s].\n", post_id);
        Style_resetStyle();
        return;
    }

    // Sudah pernah vote → cek jenisnya
    if (strCompare(VoteType(LinkedListVoting_getElement(*votes, idx)), "UPVOTE") == 0) {
        UpvotesComment(*c)--;
        LinkedListVoting_remove(votes, idx);
        decreaseUserKarma(users, AuthorIdComment(*c), 1); 
        printSuccess("Anda sudah membatalkan upvote pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(GreenBright);
        printf(" di post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
    } else {
        DownvotesComment(*c)--;
        LinkedListVoting_remove(votes, idx);
        increaseUserKarma(users, AuthorIdComment(*c), 1);
        printSuccess("Anda sudah membatalkan downvote pada komentar #");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(GreenBright);
        printf(" di post ");
        Style_setTextColor(CyanBright);
        printf("[%s].\n", post_id);
        Style_resetStyle();
    }
}

char* changeIntUserToString(int userIntId){ char userIdStr[MAX_ID+1]; sprintf(userIdStr, "USER%03d", userIntId); return strDuplicate(userIdStr); }

void changeIntegerUserToString(int userIntId, char *buffer) {
    sprintf(buffer, "USER%03d", userIntId);
}

int changeStringUserToInteger(const char *userIdStr) {
    int userIntId;
    sscanf(userIdStr, "USER%d", &userIntId);
    return userIntId;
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
