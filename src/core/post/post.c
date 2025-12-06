#include "core/post/post.h"
#include "adt/mesin-abstrak/config.h" 
#include "core/comment/comment-manager.h"
#include "utils/string/string.h"
#include "utils/style/style.h"
#include "core/badword/badword.h"
#include <stdio.h>
#include <stdlib.h>

static void printPostBanner()
{
    Style_setTextColorRGB(255, 199, 95);
    Style_setBold(true);
    printf("   _ (`-.                .-')    .-') _    \n");
    printf("  ( (OO  )              ( OO ). (  OO) )   \n");
    printf(" _.`     \\ .-'),-----. (_)---\\_)/     '._  \n");
    printf("(__...--''( OO'  .-.  '/    _ | |'--...__) \n");
    printf(" |  /  | |/   |  | |  |\\  :` `. '--.  .--' \n");
    printf(" |  |_.' |\\_) |  |\\|  | '..`''.)   |  |    \n");
    printf(" |  .___.'  \\ |  | |  |.-._)   \\   |  |    \n");
    printf(" |  |        `'  '-'  '\\       /   |  |    \n");
    printf(" `--'          `-----'  `-----'    `--'    \n");
    Style_resetStyle();
    printf("\n");
}

static void printError(const char *msg)
{
    Style_setTextColor(RedBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printWarn(const char *msg)
{
    Style_setTextColor(YellowBright);
    printf("%s", msg);
    Style_resetStyle();
}

int getSubgrodditIndex(Word wName) {
    int len = LinkedListSubgrodit_length(globalListSubgroddit);
    char *searchName = wordToString(wName);

    for (int i = 0; i < len; i++) {
        Subgrodit current = LinkedListSubgrodit_getElement(globalListSubgroddit, i);
        if (strCompare(searchName, NamaSubgrodit(current)) == 0) {
            free(searchName);
            return i;
        }
    }
    free(searchName);
    return -1;
}

void readInputToBuffer(char *outputBuffer, int maxLength) {
    STARTWORD(NULL);
    
    outputBuffer[0] = '\0';
    int currentLen = 0;

    if (currentChar == MARK && currentWord.Length == 0) { 
        return; 
    }

    while (1) {
        char *word = wordToString(currentWord);
        int wordLen = strLength(word);
        
        if (currentLen + wordLen + 1 >= maxLength) {
            free(word);
            break; 
        }

        if (currentLen > 0) {
            outputBuffer[currentLen++] = ' ';
            outputBuffer[currentLen] = '\0';
        }

        int j = 0;
        while (word[j] != '\0') {
            outputBuffer[currentLen++] = word[j++];
        }
        outputBuffer[currentLen] = '\0';
        free(word);

        if (currentChar == MARK) break;
        
        ADVWORD();
    }
}

Post createPost(const char *post_id, const char *subgrodit_id,
                const char *author_id, const char *title, const char *content,
                DateTime created_at) {
    Post p;
    strNCopy(PostId(p), post_id, MAX_ID);
    strNCopy(SubgroditIdPost(p), subgrodit_id, MAX_ID);
    strNCopy(AuthorId(p), author_id, MAX_ID);
    strNCopy(Title(p), title, MAX_LENGTH);
    strNCopy(Content(p), content, MAX_CONTENT_LENGTH);
    CreatedAtPost(p) = created_at;
    Upvotes(p) = 0;
    Downvotes(p) = 0;
    
    p.comments = TreeComment_create(createComment(-1, post_id, author_id, -1, "ROOT"));
    
    return p;
}

void runPost() {
    if (strIsEmpty(activeUserId)) {
        printError("Anda harus login terlebih dahulu untuk membuat postingan!\n");
        return;
    }

    printPostBanner();

    Style_setTextColor(YellowBright);
    printf("Masukkan nama Subgroddit: \n>> ");
    Style_resetStyle();
    STARTWORD(NULL);

    if (currentChar == MARK && currentWord.Length == 0) return;

    char *subNameStr = wordToString(currentWord);
    
    int subIdx = getSubgrodditIndex(currentWord);
    if (subIdx == -1) {
        printError("Subgroddit ");
        Style_setTextColor(CyanBright);
        printf("%s", subNameStr);
        Style_setTextColor(RedBright);
        printf(" belum ditemukan!\n");
        Style_resetStyle();
        printWarn("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n");
        free(subNameStr);
        return;
    }

    Subgrodit targetSub = LinkedListSubgrodit_getElement(globalListSubgroddit, subIdx);
    free(subNameStr);

    Style_setTextColor(YellowBright);
    printf("Masukkan judul post:\n>> ");
    Style_resetStyle();
    char title[MAX_LENGTH + 1];
    readInputToBuffer(title, MAX_LENGTH);

    // Cek apakah ada badword dalam judul
    LinkedListStr detectedBadwordInTitle = detectBadword(title);
    if (!LinkedListStr_isEmpty(detectedBadwordInTitle)) {
        printError("Post tidak dapat ditambahkan karena judul mengandung kata kasar: ");
        while (!LinkedListStr_isEmpty(detectedBadwordInTitle)) {
            const char* badword = LinkedListStr_front(detectedBadwordInTitle);
            Style_setTextColor(RedBright);
            printf("\"");
            Style_setTextColor(MagentaBright);
            printf("%s", badword);
            Style_setTextColor(RedBright);
            printf("\"");
            LinkedListStr_popFront(&detectedBadwordInTitle);
            if (!LinkedListStr_isEmpty(detectedBadwordInTitle)) {
                printf(", ");
            }
        }
        printf("\n");
        Style_resetStyle();
        LinkedListStr_free(&detectedBadwordInTitle);
        return;
    }
    else {
        LinkedListStr_free(&detectedBadwordInTitle);
    }

    Style_setTextColor(YellowBright);
    printf("Masukkan konten post:\n>> ");
    Style_resetStyle();
    char content[MAX_CONTENT_LENGTH + 1];
    readInputToBuffer(content, MAX_CONTENT_LENGTH);

    // Cek apakah ada badword dalam konten
    LinkedListStr detectedBadwordInContent = detectBadword(content);
    if (!LinkedListStr_isEmpty(detectedBadwordInContent)) {
        printError("Post tidak dapat ditambahkan karena konten mengandung kata kasar: ");
        while (!LinkedListStr_isEmpty(detectedBadwordInContent)) {
            const char* badword = LinkedListStr_front(detectedBadwordInContent);
            Style_setTextColor(RedBright);
            printf("\"");
            Style_setTextColor(MagentaBright);
            printf("%s", badword);
            Style_setTextColor(RedBright);
            printf("\"");
            LinkedListStr_popFront(&detectedBadwordInContent);
            if (!LinkedListStr_isEmpty(detectedBadwordInContent)) {
                printf(", ");
            }
        }
        printf("\n");
        Style_resetStyle();
        LinkedListStr_free(&detectedBadwordInContent);
        return;
    }
    else {
        LinkedListStr_free(&detectedBadwordInContent);
    }

    increasingPostID++;
    char idString[MAX_ID];
    sprintf(idString, "P%03d", increasingPostID); 

    DateTime current = getCurrentDateTime();

    Post newPost = createPost(idString, SubgroditId(targetSub), activeUserId, title, content, current);

    LinkedListPost_pushBack(&globalListPost, newPost);
    Trie_insert(&globalPostTitleDictionary, newPost.title);

    Style_setTextColor(GreenBright);
    printf("\nPost berhasil dibuat dengan ID: ");
    Style_setTextColor(CyanBright);
    printf("%s", idString);
    Style_setTextColor(GreenBright);
    printf(" di Subgroddit ");
    Style_setTextColor(MagentaBright);
    printf("%s", NamaSubgrodit(targetSub));
    Style_setTextColor(GreenBright);
    printf("!\n");
    Style_resetStyle();
}

void runViewPost(Word wPostID) {
    char *postIDStr = wordToString(wPostID);
    
    Post *p = LinkedListPost_findPointerById(globalListPost, postIDStr);
    
    if (p == NULL) {
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", postIDStr);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        free(postIDStr);
        return;
    }

    Subgrodit *sg = LinkedListSubgrodit_findPointerById(globalListSubgroddit, p->subgrodit_id);
    
    if (sg == NULL) {
        int len = LinkedListSubgrodit_length(globalListSubgroddit);
        for (int i = 0; i < len; i++) {
            Subgrodit *temp = LinkedListSubgrodit_getElementPointer(globalListSubgroddit, i);
            if (strCompare(temp->subgrodit_id, p->subgrodit_id) == 0) {
                sg = temp;
                break;
            }
        }
    }

    char *subName = (sg != NULL) ? sg->nama : "Unknown";

    User *author = LinkedListUser_findPointerById(globalListUser, p->author_id);
    char *authorName = (author != NULL) ? author->username : p->author_id;

    printPostBanner();

    Style_setTextColor(MagentaBright);
    printf("[%s] ", subName);
    Style_setTextColor(CyanBright);
    printf("%s\n", p->title);
    Style_resetStyle();

    Style_setTextColor(YellowBright);
    printf("oleh: ");
    Style_setTextColor(MagentaBright);
    printf("%s ", authorName);
    Style_setTextColor(YellowBright);
    printf("(%04d-%02d-%02d %02d:%02d:%02d)\n\n", 
        p->created_at.year, p->created_at.month, p->created_at.day,
        p->created_at.hour, p->created_at.minute, p->created_at.second
    );
    Style_resetStyle();
    
    printf("%s\n\n", p->content);
    Style_setTextColor(GreenBright);
    printf("Upvotes: %d\n", p->upvotes);
    Style_setTextColor(RedBright);
    printf("Downvotes: %d\n\n", p->downvotes);
    Style_resetStyle();

    Style_setTextColor(YellowBright);
    printf("Komentar:\n");
    Style_resetStyle();
    if (p->comments.children == NULL || LinkedListTreeComment_isEmpty(*p->comments.children)) {
        printWarn("Belum ada komentar.\n");
    } else {
        printPostComments(p, globalListUser);
    }
    
    free(postIDStr);
}

void inputContent(char *outputBuffer) {
    readInputToBuffer(outputBuffer, MAX_CONTENT_LENGTH);
}

void runDeletePost(Word wPostID) {
    char *postIDStr = wordToString(wPostID);
    
    int idx = LinkedListPost_findIndexById(globalListPost, postIDStr);
    
    if (idx == -1) {
        printError("Post dengan ID ");
        Style_setTextColor(CyanBright);
        printf("%s", postIDStr);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan!\n");
        Style_resetStyle();
        printWarn("Anda tidak bisa menghapus fakta bahwa dia tidak denganmu </3!!\n");
        free(postIDStr);
        return;
    }

    Post p = LinkedListPost_getElement(globalListPost, idx);

    if (strCompare(activeUserId, p.author_id) != 0) {
        printError("Anda bukan pembuat post ");
        Style_setTextColor(CyanBright);
        printf("[%s]!\n", postIDStr);
        Style_setTextColor(RedBright);
        printf("Hanya pembuat post yang dapat menghapus postingan ini.\n");
        Style_resetStyle();
        free(postIDStr);
        return;
    }

    Style_setTextColor(YellowBright);
    printf("Apakah Anda yakin ingin menghapus post ");
    Style_setTextColor(CyanBright);
    printf("[%s] \"%s\"", postIDStr, p.title);
    Style_setTextColor(YellowBright);
    printf("? (Y/N)\n>> ");
    Style_resetStyle();
    
    STARTWORD(NULL);
    
    char *answer = wordToString(currentWord);
    
    if (strICompare(answer, "Y") == 0) {
        refundKarmaForPost(&p, &globalListUser);
        Voting_removeAllForPost(&globalListVoting, postIDStr);
        if (p.comments.children != NULL) {
            LinkedListTreeCommentNode *cur = p.comments.children->front;
            while (cur != NULL) {
                refundKarmaAndRemoveVotesCommentSubtree(&cur->value, &globalListUser, &globalListVoting);
                cur = cur->next;
            }

            TreeComment_freeChildren(&p.comments); 
            free(p.comments.children); 
        }
        Trie_remove(&globalPostTitleDictionary, p.title);
        LinkedListPost_remove(&globalListPost, idx);
        
        Style_setTextColor(GreenBright);
        printf("\nPost [%s] dan seluruh komentar terkait berhasil dihapus.\n", postIDStr);
        Style_resetStyle();
    } else {
        printWarn("\nPenghapusan postingan dibatalkan.\n");
    }

    free(answer);
    free(postIDStr);
}
