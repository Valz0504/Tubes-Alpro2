#include "comment-manager.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include "utils/style/style.h"
#include "utils/string/string.h"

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

// Fungsi helper untuk mengecek apakah substring ada di dalam string (case insensitive)
static boolean containsBadword(const char* content, const char* badword) {
    int contentLen = strLength(content);
    int badwordLen = strLength(badword);
    
    if (badwordLen == 0 || contentLen < badwordLen) return false;
    
    for (int i = 0; i <= contentLen - badwordLen; i++) {
        // Cek apakah karakter sebelumnya adalah huruf (bukan awal kata)
        if (i > 0) {
            char prev = content[i - 1];
            if ((prev >= 'a' && prev <= 'z') || (prev >= 'A' && prev <= 'Z')) {
                continue; // Skip jika bukan awal kata
            }
        }
        
        boolean match = true;
        for (int j = 0; j < badwordLen && match; j++) {
            char c1 = content[i + j];
            char c2 = badword[j];
            // Convert ke lowercase
            if (c1 >= 'A' && c1 <= 'Z') c1 = c1 + ('a' - 'A');
            if (c2 >= 'A' && c2 <= 'Z') c2 = c2 + ('a' - 'A');
            if (c1 != c2) match = false;
        }
        
        if (match) {
            // Cek apakah karakter setelahnya adalah huruf (bukan akhir kata)
            int endIdx = i + badwordLen;
            if (endIdx < contentLen) {
                char next = content[endIdx];
                if ((next >= 'a' && next <= 'z') || (next >= 'A' && next <= 'Z')) {
                    continue; // Skip jika bukan akhir kata
                }
            }
            return true;
        }
    }
    return false;
}

// Fungsi untuk mengecek badword dan mengembalikan badword yang terdeteksi (NULL jika tidak ada)
static const char* detectBadword(const char* content) {
    for (int i = 0; i < badwordCount; i++) {
        if (containsBadword(content, badwordDictionary[i])) {
            return badwordDictionary[i];
        }
    }
    return NULL;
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
    const char* detectedBadword = detectBadword(finalContent);
    if (detectedBadword != NULL) {
        printError("Komentar tidak dapat ditambahkan karena mengandung kata kasar: \"");
        Style_setTextColor(MagentaBright);
        printf("%s", detectedBadword);
        Style_setTextColor(RedBright);
        printf("\"\n");
        Style_resetStyle();
        return;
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

void deleteComment(const char* post_id, int comment_id, const char* author_id, LinkedListPost* posts){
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
                     ? (isLast ? "|__ " : "|-- ")
                     : "|   ");
    }

    User *author = LinkedListUser_findPointerById(users, node->comment.author_id);

    Style_setTextColor(GreenBright);
    printf("[%d] ", node->comment.comment_id);
    Style_setTextColor(MagentaBright);
    printf("(%s): ", author ? author->username : node->comment.author_id);
    Style_setTextColor(CyanBright);
    printf("%s\n", node->comment.content);
    Style_resetStyle();

    // Print vote info di bawah komentar, bukan sebagai sibling child
    for (int i = 0; i < depth; i++) {
        printf("%s", (i == depth - 1) ? "    " : "│   ");
    }
    Style_setTextColor(YellowBright);
    printf("   upvotes: ");
    Style_setTextColor(GreenBright);
    printf("%d", node->comment.upvotes);
    Style_setTextColor(YellowBright);
    printf(", downvotes: ");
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
