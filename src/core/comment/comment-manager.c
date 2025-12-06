#include "comment-manager.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include "utils/style/style.h"
#include "utils/string/string.h"
#include "core/badword/badword.h"

static void printCommentBanner()
{
    Style_setTextColorRGB(255, 199, 95);
    Style_setBold(true);
    printf("                        _   .-')    _   .-')       ('-.       .-') _  .-') _    \n");
    printf("                       ( '.( OO )_ ( '.( OO )_   _(  OO)     ( OO ) )(  OO) )   \n");
    printf("   .-----.  .-'),-----. ,--.   ,--.),--.   ,--.)(,------.,--./ ,--,' /     '._  \n");
    printf("  '  .--./ ( OO'  .-.  '|   `.'   | |   `.'   |  |  .---'|   \\ |  |\\ |'--...__) \n");
    printf("  |  |('-. /   |  | |  ||         | |         |  |  |    |    \\|  | )'--.  .--' \n");
    printf(" /_) |OO  )\\_) |  |\\|  ||  |'.'|  | |  |'.'|  | (|  '--. |  .     |/    |  |    \n");
    printf(" ||  |`-'|   \\ |  | |  ||  |   |  | |  |   |  |  |  .--' |  |\\    |     |  |    \n");
    printf("(_'  '--'\\    `'  '-'  '|  |   |  | |  |   |  |  |  `---.|  | \\   |     |  |    \n");
    printf("   `-----'      `-----' `--'   `--' `--'   `--'  `------'`--'  `--'     `--'    \n");
    Style_resetStyle();
    printf("\n");
}

static void printError(const char *msg)
{
    Style_setTextColor(RedBright);
    printf("%s", msg);
    Style_resetStyle();
}

void commentOnPost(const char* author_id, const char* post_id, const char* content, int parent_comment_id, LinkedListPost* posts){
    printCommentBanner();
    const char *finalContent = content;

    char localBuffer[MAX_CONTENT_LENGTH];
    if (finalContent == NULL || finalContent[0] == '\0') {
        Style_setTextColor(YellowBright);
        printf("Masukkan komentar: ");
        Style_resetStyle();

        STARTWORD(NULL);
        int len = 0;
        localBuffer[0] = '\0';
        while (1) {
            if (len > 0 && currentWord.Length > 0 && len < MAX_CONTENT_LENGTH - 1) {
                localBuffer[len++] = ' ';
            }
            for (int i = 0; i < currentWord.Length && len < MAX_CONTENT_LENGTH - 1; i++) {
                localBuffer[len++] = currentWord.TabWord[i];
            }
            localBuffer[len] = '\0';

            if (currentChar == MARK) break;
            ADVWORD();
        }

        while (len > 0 && localBuffer[len - 1] == ';') {
            localBuffer[--len] = '\0';
        }

        if (len == 0) {
            printError("Komentar gagal dibaca!\n\n");
            return;
        }

        finalContent = localBuffer;
    }

    // Cek apakah ada badword dalam komentar
    LinkedListStr detectedBadword = detectBadword(finalContent);
    if (!LinkedListStr_isEmpty(detectedBadword)) {
        printError("Komentar tidak dapat ditambahkan karena mengandung kata kasar: ");
        while (!LinkedListStr_isEmpty(detectedBadword)) {
            const char* badword = LinkedListStr_front(detectedBadword);
            Style_setTextColor(RedBright);
            printf("\"");
            Style_setTextColor(MagentaBright);
            printf("%s", badword);
            Style_setTextColor(RedBright);
            printf("\"");
            LinkedListStr_popFront(&detectedBadword);
            if (!LinkedListStr_isEmpty(detectedBadword)) {
                printf(", ");
            }
        }
        printf("\n");
        Style_resetStyle();
        LinkedListStr_free(&detectedBadword);
        return;
    }
    else {
        LinkedListStr_free(&detectedBadword);
    }

    // Cek apakah postingan ada
    Post* p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL){
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        return;
    }

    // Cek apakah parent_comment_id adalah -1 (komentar langsung pada post)
    if (parent_comment_id == -1){
        // Tambah komentar langsung pada post
        int new_comment_id = increasingCommentID++;
        
        Comment new_comment = createComment(new_comment_id, post_id, author_id, -1, finalContent);
        TreeComment_addChildValue(&Comments(*p), new_comment);
        
        Style_setTextColor(GreenBright);
        printf("Komentar berhasil ditambahkan ke post ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(GreenBright);
        printf(".\n");
        Style_resetStyle();
    } 
    else { //Reply pada komentar tertentu
        // Cari apakah id komentar parent ada
        TreeComment* parent_tree = TreeComment_findTreeById(&Comments(*p), parent_comment_id);
        if (parent_tree == NULL){
            printError("Komentar dengan ID ");
            Style_setTextColor(CyanBright);
            printf("%d", parent_comment_id);
            Style_setTextColor(RedBright);
            printf(" tidak ditemukan pada post ");
            Style_setTextColor(CyanBright);
            printf("%s", post_id);
            Style_setTextColor(RedBright);
            printf("!\n");
            Style_resetStyle();
            return;
        }
        // Tambah komentar pada parent_tree
        int new_comment_id = increasingCommentID++;
        Comment new_comment = createComment(new_comment_id, post_id, author_id, parent_comment_id, finalContent);
        TreeComment_addChildValue(parent_tree, new_comment);
        Style_setTextColor(GreenBright);
        printf("Komentar berhasil ditambahkan ke komentar ");
        Style_setTextColor(CyanBright);
        printf("%d", parent_comment_id);
        Style_setTextColor(GreenBright);
        printf(".\n");
        Style_resetStyle();
    }
}

void deleteComment(const char* post_id, int comment_id, const char* author_id, LinkedListPost* posts, LinkedListUser* users, LinkedListVoting* votes){
    // Cek apakah postingan ada
    Post* p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL){
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        return;
    }

    // Cek apakah komentar ada
    TreeComment* target_comment = TreeComment_findTreeById(&Comments(*p), comment_id);
    if (target_comment == NULL){
        printError("Komentar dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan pada post ");
        Style_setTextColor(CyanBright);
        printf("%s", post_id);
        Style_setTextColor(RedBright);
        printf("!\n");
        Style_resetStyle();
        return;
    }

    // Cek apakah author_id sesuai
    if (strCompare(AuthorIdComment(target_comment->comment), author_id) != 0){
        printError("Anda tidak memiliki izin untuk menghapus komentar ID ");
        Style_setTextColor(CyanBright);
        printf("%d", comment_id);
        Style_setTextColor(RedBright);
        printf("!\n");
        Style_resetStyle();
        return;
    }

    refundKarmaCommentSubtree(target_comment, users, votes);

    // Hapus komentar
    TreeComment_removeChildTree(&Comments(*p), comment_id);
    Style_setTextColor(GreenBright);
    printf("Komentar dengan ID %d dan semua reply di bawahnya berhasil dihapus dari post ", comment_id);
    Style_setTextColor(CyanBright);
    printf("%s.\n", post_id);
    Style_resetStyle();

}

void TreeComment_print(TreeComment *node, int depth, int isLast, LinkedListUser users) {
    if (node == NULL) return;

    // Print indentasi
    for (int i = 0; i < depth; i++) {
        printf("%s", (i == depth - 1)
                     ? (isLast ? "└── " : "├── ")
                     : "│   ");
    }

    User *author = LinkedListUser_findPointerById(users, node->comment.author_id);

    Style_setTextColor(GreenBright);
    printf("[%d] ", node->comment.comment_id);
    Style_setTextColor(MagentaBright);
    printf("(%s): ", author ? author->username : node->comment.author_id);
    Style_setTextColor(CyanBright);
    printf("%s\n", node->comment.content);
    Style_resetStyle();

    for (int i = 0; i < depth; i++) {
        printf("%s", (i == depth - 1) ? "    " : "│   ");
    }
    Style_setTextColor(BlueBright);
    printf("   ↑ ");
    Style_setTextColor(BlueBright);
    printf("%d", node->comment.upvotes);
    Style_setTextColor(RedBright);
    printf(" ↓ ");
    Style_setTextColor(RedBright);
    printf("%d\n", node->comment.downvotes);
    Style_resetStyle();

    // Child
    int count = LinkedListTreeComment_length(*node->children);
    int idx = 0;

    for (LinkedListTreeCommentNode *p = node->children->front;
         p != NULL;
         p = p->next)
    {
        int last = (++idx == count);
        TreeComment_print(&p->value, depth + 1, last, users);
    }
}

void printPostComments(Post *post, LinkedListUser users) {

    int childCount = LinkedListTreeComment_length(*post->comments.children);

    int idx = 0;
    for (LinkedListTreeCommentNode *p = post->comments.children->front; p != NULL; p = p->next) {
        idx++;
        int lastChild = (idx == childCount);
        TreeComment_print(&p->value, 0, lastChild, users);
    }
}

void refundKarmaCommentSubtree(TreeComment *node, LinkedListUser *users, LinkedListVoting *votes)
{
    if (node == NULL) return;

    if (node->children != NULL) {
        LinkedListTreeCommentNode *cur = node->children->front; 
        while (cur != NULL) {
            refundKarmaCommentSubtree(&cur->value, users, votes);
            cur = cur->next;
        }
    }

    int delta = node->comment.upvotes - node->comment.downvotes;

    User *u = LinkedListUser_findPointerById(*users, node->comment.author_id); 
    if (u != NULL) {
        u->karma -= delta;
    }

    Voting_removeAllForCommentId(votes, node->comment.comment_id);

}

void Voting_removeAllForCommentId(LinkedListVoting *votes, int comment_id)
{
    if (!votes) return;

    for (int uid = 1; uid <= 999; uid++) {
        while (1) {
            int idx = LinkedListVoting_findCommentTarget(*votes, uid, "COMMENT", comment_id);
            if (idx < 0) break;
            LinkedListVoting_remove(votes, idx);
        }
    }

}

void Voting_removeAllForPost(LinkedListVoting *votes, const char *post_id)
{
    if (!votes) return;

    for (int uid = 1; uid <= 999; uid++) {
        while (1) {
            int idx = LinkedListVoting_findPostTarget(*votes, uid, "POST", post_id);
            if (idx < 0) break;
            LinkedListVoting_remove(votes, idx);
        }
    }
}

void refundKarmaForPost(Post *p, LinkedListUser *users)
{
    int delta = p->upvotes - p->downvotes;
    User *u = LinkedListUser_findPointerById(*users, p->author_id);
    if (u) u->karma -= delta;
}

void refundKarmaAndRemoveVotesCommentSubtree(TreeComment *node, LinkedListUser *users, LinkedListVoting *votes)
{
    if (!node) return;

    if (node->children != NULL) {
        LinkedListTreeCommentNode *cur = node->children->front;
        while (cur != NULL) {
            refundKarmaAndRemoveVotesCommentSubtree(&cur->value, users, votes);
            cur = cur->next;
        }
    }

    int delta = node->comment.upvotes - node->comment.downvotes;
    User *u = LinkedListUser_findPointerById(*users, node->comment.author_id);
    if (u) u->karma -= delta;

    Voting_removeAllForCommentId(votes, node->comment.comment_id); 
}