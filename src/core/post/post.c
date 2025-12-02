#include "core/post/post.h"
#include "adt/mesin-abstrak/config.h" 
#include "core/comment/comment-manager.h"
#include "utils/string/string.h"
#include <stdio.h>
#include <stdlib.h>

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
        printf("Anda harus login terlebih dahulu untuk membuat postingan!\n");
        return;
    }

    printf("Masukkan nama Subgroddit: \n>> ");
    STARTWORD(NULL);

    if (currentChar == MARK && currentWord.Length == 0) return;

    char *subNameStr = wordToString(currentWord);
    
    int subIdx = getSubgrodditIndex(currentWord);
    if (subIdx == -1) {
        printf("Subgroddit %s belum ditemukan!\n", subNameStr);
        printf("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n");
        free(subNameStr);
        return;
    }

    Subgrodit targetSub = LinkedListSubgrodit_getElement(globalListSubgroddit, subIdx);
    free(subNameStr);

    printf("Masukkan judul post:\n>> ");
    char title[MAX_LENGTH + 1];
    readInputToBuffer(title, MAX_LENGTH);

    printf("Masukkan konten post:\n>> ");
    char content[MAX_CONTENT_LENGTH + 1];
    readInputToBuffer(content, MAX_CONTENT_LENGTH);

    increasingPostID++;
    char idString[MAX_ID];
    sprintf(idString, "P%03d", increasingPostID); 

    DateTime current = getCurrentDateTime();

    Post newPost = createPost(idString, SubgroditId(targetSub), activeUserId, title, content, current);

    LinkedListPost_pushBack(&globalListPost, newPost);
    Trie_insert(&globalPostTitleDictionary, newPost.title);

    printf("\nPost berhasil dibuat dengan ID: %s di Subgroddit %s!\n", idString, NamaSubgrodit(targetSub));
}

void runViewPost(Word wPostID) {
    char *postIDStr = wordToString(wPostID);
    
    Post *p = LinkedListPost_findPointerById(globalListPost, postIDStr);
    
    if (p == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postIDStr);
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

    printf("[%s] %s\n", subName, p->title);
    printf("oleh: %s (%04d-%02d-%02d %02d:%02d:%02d)\n\n", 
        authorName, 
        p->created_at.year, p->created_at.month, p->created_at.day,
        p->created_at.hour, p->created_at.minute, p->created_at.second
    );
    
    printf("%s\n\n", p->content);
    printf("Upvotes: %d\n", p->upvotes);
    printf("Downvotes: %d\n\n", p->downvotes);

    printf("Komentar:\n");
    if (p->comments.children == NULL || LinkedListTreeComment_isEmpty(*p->comments.children)) {
        printf("Belum ada komentar.\n");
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
        printf("Post dengan ID %s tidak ditemukan!\n", postIDStr);
        printf("Anda tidak bisa menghapus fakta bahwa dia tidak dengan mu </3!!\n");
        free(postIDStr);
        return;
    }

    Post p = LinkedListPost_getElement(globalListPost, idx);

    if (strCompare(activeUserId, p.author_id) != 0) {
        printf("Anda bukan pembuat post [%s]!\n", postIDStr);
        printf("Hanya pembuat post yang dapat menghapus postingan ini.\n");
        free(postIDStr);
        return;
    }

    printf("Apakah Anda yakin ingin menghapus post [%s] \"%s\"? (Y/N)\n>> ", postIDStr, p.title);
    
    STARTWORD(NULL);
    
    char *answer = wordToString(currentWord);
    
    if (strICompare(answer, "Y") == 0) {
        if (p.comments.children != NULL) {
            TreeComment_freeChildren(&p.comments); 
            free(p.comments.children); 
        }
        Trie_remove(&globalPostTitleDictionary, p.title);
        LinkedListPost_remove(&globalListPost, idx);
        
        printf("\nPost [%s] dan seluruh komentar terkait berhasil dihapus.\n", postIDStr);
    } else {
        printf("\nPenghapusan postingan dibatalkan.\n");
    }

    free(answer);
    free(postIDStr);
}