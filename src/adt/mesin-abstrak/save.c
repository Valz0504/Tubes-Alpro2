#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "adt/mesin-abstrak/config.h"
#include "utils/string/string.h"
#include "utils/hash/sha256.h"
#include "utils/encrypt/encrypt616.h"
#include "utils/style/style.h"

static void printSaveBanner()
{
    Style_setTextColor(Blue);
    Style_setBold(true);
    printf("  .-')     ('-.          (`-.      ('-.   \n");
    printf(" ( OO ).  ( OO ).-.    _(OO  )_  _(  OO)  \n");
    printf("(_)---\\_) / . --. /,--(_/   ,. \\(,------. \n");
    printf("/    _ |  | \\-.  \\ \\   \\   /(__/ |  .---' \n");
    printf("\\  :` `..-'-'  |  | \\   \\ /   /  |  |     \n");
    printf(" '..`''.)\\| |_.'  |  \\   '   /, (|  '--.  \n");
    printf(".-._)   \\ |  .-.  |   \\     /__) |  .--'  \n");
    printf("\\       / |  | |  |    \\   /     |  `---. \n");
    printf(" `-----'  `--' `--'     `-'      `------' \n");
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

void writeBadwordsDFS(TrieAhoCorasick *node, FILE *file)
{
    if (node == NULL) return;

    if (!strIsEmpty(node->kata)) {
        if (encryptionEnabled) {
            Word encrypted;
            strNCopy(encrypted.TabWord, node->kata, MAX_LENGTH);
            encrypted.Length = strLength(node->kata);
            fprintf(file, "%s\n", wordToString(encryptWord(encrypted)));
        }
        else {
            fprintf(file, "%s\n", node->kata);
        }
    }

    for (int i = 0; i < TRIE_CHAR; i++) {
        TrieAhoCorasick *child = node->next[i];
        if (child != NULL && child->parent == node) {
            writeBadwordsDFS(child, file);
        }
    }
}

void saveCommentRecursive(FILE *file, TreeComment *tree) {
    if (tree == NULL) return;
    
    Comment c = tree->comment;
    
    if (c.comment_id != -1) {
        if (encryptionEnabled) {
            Word encrypted[7];
            snprintf(encrypted[0].TabWord, MAX_ID, "%d", c.comment_id);
            encrypted[0].Length = strLength(encrypted[0].TabWord);
            strNCopy(encrypted[1].TabWord, c.post_id, MAX_ID);
            encrypted[1].Length = strLength(c.post_id);
            strNCopy(encrypted[2].TabWord, c.author_id, MAX_ID);
            encrypted[2].Length = strLength(c.author_id);
            snprintf(encrypted[3].TabWord, MAX_ID, "%d", c.parent_comment_id);
            encrypted[3].Length = strLength(encrypted[3].TabWord);
            strNCopy(encrypted[4].TabWord, c.content, MAX_WORD);
            encrypted[4].Length = strLength(c.content);
            snprintf(encrypted[5].TabWord, MAX_WORD, "%d", c.upvotes);
            encrypted[5].Length = strLength(encrypted[5].TabWord);
            snprintf(encrypted[6].TabWord, MAX_WORD, "%d", c.downvotes);
            encrypted[6].Length = strLength(encrypted[6].TabWord);
            fprintf(file, "%s,%s,%s,%s,\"%s\",%s,%s\n",
                wordToString(encryptWord(encrypted[0])),
                wordToString(encryptWord(encrypted[1])),
                wordToString(encryptWord(encrypted[2])),
                wordToString(encryptWord(encrypted[3])),
                wordToString(encryptWord(encrypted[4])),
                wordToString(encryptWord(encrypted[5])),
                wordToString(encryptWord(encrypted[6]))
            );
        }
        else {
            fprintf(file, "%d,%s,%s,%d,\"%s\",%d,%d\n",
                c.comment_id,
                c.post_id,
                c.author_id,
                c.parent_comment_id,
                c.content,
                c.upvotes,
                c.downvotes
            );
        }
    }
    
    if (tree->children != NULL) {
        LinkedListTreeCommentNode *node = tree->children->front;
        while (node != NULL) {
            saveCommentRecursive(file, &(node->value));
            node = node->next;
        }
    }
}

void savePost(const char *folder) {
    char path[256];
    buildDataPath(path, folder, "post.csv");
    
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk ditulis.\n", path);
        return;
    }
    
    if (encryptionEnabled) {
        fprintf(file, "ENCRYPTED\n");
        Word encrypted;
        strNCopy(encrypted.TabWord, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes", MAX_WORD);
        encrypted.Length = strLength("post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes");
        fprintf(file, "%s\n", wordToString(encryptWord(encrypted)));
    }
    else {
        fprintf(file, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");
    }
    
    LinkedListPostNode *node = globalListPost.front;
    while (node != NULL) {
        Post p = node->value;
        
        if (encryptionEnabled) {
            Word encrypted[8];
            strNCopy(encrypted[0].TabWord, p.post_id, MAX_ID);
            encrypted[0].Length = strLength(p.post_id);
            strNCopy(encrypted[1].TabWord, p.subgrodit_id, MAX_ID);
            encrypted[1].Length = strLength(p.subgrodit_id);
            strNCopy(encrypted[2].TabWord, p.author_id, MAX_ID);
            encrypted[2].Length = strLength(p.author_id);
            strNCopy(encrypted[3].TabWord, p.title, MAX_LENGTH);
            encrypted[3].Length = strLength(p.title);
            strNCopy(encrypted[4].TabWord, p.content, MAX_CONTENT_LENGTH);
            encrypted[4].Length = strLength(p.content);
            snprintf(encrypted[5].TabWord, MAX_WORD, "%04d-%02d-%02d %02d:%02d:%02d",
                p.created_at.year,
                p.created_at.month,
                p.created_at.day,
                p.created_at.hour,
                p.created_at.minute,
                p.created_at.second
            );
            encrypted[5].Length = strLength(encrypted[5].TabWord);
            snprintf(encrypted[6].TabWord, MAX_WORD, "%d", p.upvotes);
            encrypted[6].Length = strLength(encrypted[6].TabWord);
            snprintf(encrypted[7].TabWord, MAX_WORD, "%d", p.downvotes);
            encrypted[7].Length = strLength(encrypted[7].TabWord);
            fprintf(file, "%s,%s,%s,%s,%s,%s,%s,%s\n",
                wordToString(encryptWord(encrypted[0])),
                wordToString(encryptWord(encrypted[1])),
                wordToString(encryptWord(encrypted[2])),
                wordToString(encryptWord(encrypted[3])),
                wordToString(encryptWord(encrypted[4])),
                wordToString(encryptWord(encrypted[5])),
                wordToString(encryptWord(encrypted[6])),
                wordToString(encryptWord(encrypted[7]))
            );
        }
        else {
            fprintf(file, "%s,%s,%s,%s,%s,%04d-%02d-%02d %02d:%02d:%02d,%d,%d\n",
                p.post_id,
                p.subgrodit_id,
                p.author_id,
                p.title,
                p.content,
                p.created_at.year,
                p.created_at.month,
                p.created_at.day,
                p.created_at.hour,
                p.created_at.minute,
                p.created_at.second,
                p.upvotes,
                p.downvotes
            );
        }
        
        node = node->next;
    }
    
    fclose(file);
}

void saveUser(const char *folder) {
    char path[256];
    buildDataPath(path, folder, "user.csv");
    
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk ditulis.\n", path);
        return;
    }
    
    if (encryptionEnabled) {
        fprintf(file, "ENCRYPTED\n");
        Word encrypted;
        strNCopy(encrypted.TabWord, "user_id,username,password,karma,created_at", MAX_WORD);
        encrypted.Length = strLength("user_id,username,password,karma,created_at");
        fprintf(file, "%s\n", wordToString(encryptWord(encrypted)));
    }
    else {
        fprintf(file, "user_id,username,password,karma,created_at\n");
    }
    
    LinkedListUserNode *node = globalListUser.front;
    while (node != NULL) {
        User u = node->value;
        
        if (encryptionEnabled) {
            Word encrypted[5];
            strNCopy(encrypted[0].TabWord, u.user_id, MAX_ID);
            encrypted[0].Length = strLength(u.user_id);
            strNCopy(encrypted[1].TabWord, u.username, MAX_LENGTH);
            encrypted[1].Length = strLength(u.username);
            strNCopy(encrypted[2].TabWord, u.password, MAX_LENGTH);
            encrypted[2].Length = strLength(u.password);
            snprintf(encrypted[3].TabWord, MAX_WORD, "%d", u.karma);
            encrypted[3].Length = strLength(encrypted[3].TabWord);
            snprintf(encrypted[4].TabWord, MAX_WORD, "%04d-%02d-%02d %02d:%02d:%02d",
                u.created_at.year,
                u.created_at.month,
                u.created_at.day,
                u.created_at.hour,
                u.created_at.minute,
                u.created_at.second
            );
            encrypted[4].Length = strLength(encrypted[4].TabWord);
            fprintf(file, "%s,%s,%s,%s,%s\n",
                wordToString(encryptWord(encrypted[0])),
                wordToString(encryptWord(encrypted[1])),
                wordToString(encryptWord(encrypted[2])),
                wordToString(encryptWord(encrypted[3])),
                wordToString(encryptWord(encrypted[4]))
            );
        }
        else {
            fprintf(file, "%s,%s,%s,%d,%04d-%02d-%02d %02d:%02d:%02d\n",
                u.user_id,
                u.username,
                u.password,
                u.karma,
                u.created_at.year,
                u.created_at.month,
                u.created_at.day,
                u.created_at.hour,
                u.created_at.minute,
                u.created_at.second
            );
        }
            
        node = node->next;
    }
    
    fclose(file);
}

void saveVoting(const char *folder) {
    char path[256];
    buildDataPath(path, folder, "voting.csv");
    
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk ditulis.\n", path);
        return;
    }
    
    if (encryptionEnabled) {
        fprintf(file, "ENCRYPTED\n");
        Word encrypted;
        strNCopy(encrypted.TabWord, "user_id,target_type,target_id,vote_type", MAX_WORD);
        encrypted.Length = strLength("user_id,target_type,target_id,vote_type");
        fprintf(file, "%s\n", wordToString(encryptWord(encrypted)));
    }
    else {
        fprintf(file, "user_id,target_type,target_id,vote_type\n");
    }
    
    LinkedListVotingNode *node = globalListVoting.front;
    while (node != NULL) {
        Voting v = node->value;
        
        if (strcmp(v.target_type, "POST") == 0) {
            if (encryptionEnabled) {
                Word encrypted[4];
                strNCopy(encrypted[0].TabWord, v.user_id, MAX_ID);
                encrypted[0].Length = strLength(v.user_id);
                strNCopy(encrypted[1].TabWord, v.target_type, MAX_LENGTH);
                encrypted[1].Length = strLength(v.target_type);
                strNCopy(encrypted[2].TabWord, v.target_id.post_id, MAX_ID);
                encrypted[2].Length = strLength(v.target_id.post_id);
                strNCopy(encrypted[3].TabWord, v.vote_type, MAX_LENGTH);
                encrypted[3].Length = strLength(v.vote_type);
                fprintf(file, "%s,%s,%s,%s\n",
                    wordToString(encryptWord(encrypted[0])),
                    wordToString(encryptWord(encrypted[1])),
                    wordToString(encryptWord(encrypted[2])),
                    wordToString(encryptWord(encrypted[3]))
                );
            }
            else {
                fprintf(file, "%s,%s,%s,%s\n",
                    v.user_id,
                    v.target_type,
                    v.target_id.post_id,
                    v.vote_type
                );
            }
        } else {
            if (encryptionEnabled) {
                Word encrypted[4];
                strNCopy(encrypted[0].TabWord, v.user_id, MAX_ID);
                encrypted[0].Length = strLength(v.user_id);
                strNCopy(encrypted[1].TabWord, v.target_type, MAX_LENGTH);
                encrypted[1].Length = strLength(v.target_type);
                snprintf(encrypted[2].TabWord, MAX_WORD, "%d", v.target_id.comment_id);
                encrypted[2].Length = strLength(encrypted[2].TabWord);
                strNCopy(encrypted[3].TabWord, v.vote_type, MAX_LENGTH);
                encrypted[3].Length = strLength(v.vote_type);
                fprintf(file, "%s,%s,%s,%s\n",
                    wordToString(encryptWord(encrypted[0])),
                    wordToString(encryptWord(encrypted[1])),
                    wordToString(encryptWord(encrypted[2])),
                    wordToString(encryptWord(encrypted[3]))
                );
            }
            else {
                fprintf(file, "%s,%s,%d,%s\n",
                    v.user_id,
                    v.target_type,
                    v.target_id.comment_id,
                    v.vote_type
                );
            }
        }
        
        node = node->next;
    }
    
    fclose(file);
}

void saveComment(const char *folder) {
    char path[256];
    buildDataPath(path, folder, "comment.csv");
    
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk ditulis.\n", path);
        return;
    }
    
    if (encryptionEnabled) {
        fprintf(file, "ENCRYPTED\n");
        Word encrypted;
        strNCopy(encrypted.TabWord, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes", MAX_WORD);
        encrypted.Length = strLength("comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes");
        fprintf(file, "%s\n", wordToString(encryptWord(encrypted)));
    }
    else {
        fprintf(file, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");
    }
    
    LinkedListPostNode *postNode = globalListPost.front;
    while (postNode != NULL) {
        saveCommentRecursive(file, &postNode->value.comments);
        postNode = postNode->next;
    }
    
    fclose(file);
}

void saveSubgroddit(const char *folder) {
    char path[256];
    buildDataPath(path, folder, "subgroddit.csv");
    
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk ditulis.\n", path);
        return;
    }
    
    if (encryptionEnabled) {
        fprintf(file, "ENCRYPTED\n");
        Word encrypted;
        strNCopy(encrypted.TabWord, "subgroddit_id,name", MAX_WORD);
        encrypted.Length = strLength("subgroddit_id,name");
        fprintf(file, "%s\n", wordToString(encryptWord(encrypted)));
    }
    else {
        fprintf(file, "subgroddit_id,name\n");
    }
    
    LinkedListSubgrodditNode *node = globalListSubgroddit.front;
    while (node != NULL) {
        Subgrodit s = node->value;
        
        if (encryptionEnabled) {
            Word encrypted[2];
            strNCopy(encrypted[0].TabWord, s.subgrodit_id, MAX_ID);
            encrypted[0].Length = strLength(s.subgrodit_id);
            strNCopy(encrypted[1].TabWord, s.nama, MAX_LENGTH);
            encrypted[1].Length = strLength(s.nama);
            fprintf(file, "%s,%s\n",
                wordToString(encryptWord(encrypted[0])),
                wordToString(encryptWord(encrypted[1]))
            );
        }
        else {
            fprintf(file, "%s,%s\n",
                s.subgrodit_id,
                s.nama
            );
        }
        
        node = node->next;
    }
    
    fclose(file);
}

void saveSocial(const char *folder) {
    char path[256];
    buildDataPath(path, folder, "social.csv");
    
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk ditulis.\n", path);
        return;
    }
    
    if (encryptionEnabled) {
        fprintf(file, "ENCRYPTED\n");
        Word encrypted;
        strNCopy(encrypted.TabWord, "user_id,following_id", MAX_WORD);
        encrypted.Length = strLength("user_id,following_id");
        fprintf(file, "%s\n", wordToString(encryptWord(encrypted)));
    }
    else {
        fprintf(file, "user_id,following_id\n");
    }
    
    LinkedListSocialNode *node = globalGraphSocial.socialList.front;
    while (node != NULL) {
        Social s = node->value;
        
        if (encryptionEnabled) {
            Word encrypted[2];
            strNCopy(encrypted[0].TabWord, s.follower_id, MAX_ID);
            encrypted[0].Length = strLength(s.follower_id);
            strNCopy(encrypted[1].TabWord, s.following_id, MAX_ID);
            encrypted[1].Length = strLength(s.following_id);
            fprintf(file, "%s,%s\n",
                wordToString(encryptWord(encrypted[0])),
                wordToString(encryptWord(encrypted[1]))
            );
        }
        else {
            fprintf(file, "%s,%s\n",
                s.follower_id,
                s.following_id
            );
        }
        
        node = node->next;
    }
    
    fclose(file);
}

void saveSecurity(const char* folder) {
    char path[256];
    buildDataPath(path, folder, "security.csv");
    
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk ditulis.\n", path);
        return;
    }
    
    if (encryptionEnabled) {
        fprintf(file, "ENCRYPTED\n");
        Word encrypted[3];
        strNCopy(encrypted[0].TabWord, "name,enabled", MAX_WORD);
        encrypted[0].Length = strLength("HASHING");
        fprintf(file, "%s\n", wordToString(encryptWord(encrypted[0])));
        strNCopy(encrypted[1].TabWord, "HASHING", MAX_WORD);
        encrypted[1].Length = strLength("HASHING");
        snprintf(encrypted[2].TabWord, 4, "%d", hashingEnabled);
        encrypted[2].Length = 1;
        fprintf(file, "%s,%s\n",
            wordToString(encryptWord(encrypted[1])),
            wordToString(encryptWord(encrypted[2]))
        );
    }
    else {
        fprintf(file, "name,enabled\n");
        fprintf(file, "HASHING,%d\n", hashingEnabled);
    }
    
    fclose(file);
}

void saveBadwords(const char *folder) {
    char path[256];
    buildDataPath(path, folder, "abusive.csv");

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk ditulis.\n", path);
        return;
    }

    if (encryptionEnabled) {
        fprintf(file, "ENCRYPTED\nABUSIVE\n");
    } else {
        fprintf(file, "ABUSIVE\n");
    }

    writeBadwordsDFS(&badwordDictionary, file);
    fclose(file);
}

void hashAllPassword() {
    for (LinkedListUserNode* node = globalListUser.front; node != NULL; node = node->next) {
        strNCopy(node->value.password, calculateHash(node->value.password).hex, MAX_LENGTH);
    }
}

void initSave() 
{
    printSaveBanner();
    Style_setTextColor(YellowBright);
    printf("Masukkan nama folder penyimpanan: ");
    Style_resetStyle();
    
    STARTWORD(NULL);

    if (currentChar != MARK) {
        printError("Masukan hanya boleh satu kata, ulang kembali inputnya!\n\n");
        return;
    }

    char folderName[MAX_LENGTH + 1];
    int idx = 0, i = 0;
    while (i < currentWord.Length) {
        if (currentWord.TabWord[i] == NEWLINE) {
            i++; continue;
        }

        folderName[idx++] = currentWord.TabWord[i++];
    }
    folderName[idx] = '\0';

    if (!isFolderExists(folderName)) {
        Style_setTextColor(YellowBright);
        printf("Belum terdapat ");
        Style_setTextColor(CyanBright);
        printf("%s", folderName);
        Style_setTextColor(YellowBright);
        printf(". Akan dilakukan pembuatan %s terlebih dahulu.\n\n", folderName);
        Style_resetStyle();
        printInfo("Mohon tunggu...\n");
        printInfo("1...\n2...\n3...\n\n");

        char folderPath[256];
        buildDataPath(folderPath, folderName, "");

        int len = strlen(folderPath);
        if (len > 0 && folderPath[len-1] == '/') {
            folderPath[len-1] = '\0';
        }
        
        int check = mkdir(folderPath, 0777);

        if (check == 0) {
            printSuccess("");
            Style_setTextColor(CyanBright);
            printf("%s", folderName);
            Style_setTextColor(GreenBright);
            printf(" sudah berhasil dibuat!\n\n");
            Style_resetStyle();
        } else {
            printError("Gagal membuat folder ");
            Style_setTextColor(CyanBright);
            printf("%s.\n\n", folderName);
            Style_resetStyle();
            return;
        }
    }

    if (hashingEnabled) {
        printInfo("Hashing sudah diaktifkan.\n");
    }
    else {
        Style_setTextColor(YellowBright);
        printf("Aktifkan hashing password? (Y/N): ");
        Style_resetStyle();

        STARTWORD(NULL);

        if (currentChar != MARK) {
            printError("Masukan hanya boleh satu kata, ulang kembali inputnya!\n\n");
            return;
        }

        if (strICompare(wordToString(currentWord), "Y") == 0) {
            printSuccess("Hashing password diaktifkan.\n");
            hashAllPassword();
            hashingEnabled = true;
        }
        else {
            printInfo("Hashing password tidak diaktifkan.\n");
        }
    }

    Style_setTextColor(YellowBright);
    printf("Apakah Anda ingin mengaktifkan enkripsi file? (Y/N): ");
    Style_resetStyle();
    STARTWORD(NULL);
    if (currentChar != MARK) {
        printError("Masukan hanya boleh satu kata, ulang kembali inputnya!\n\n");
        return;
    }

    if (strICompare(wordToString(currentWord), "Y") == 0) {
        printSuccess("Enkripsi file diaktifkan.\n");
        encryptionEnabled = true;
    }
    else {
        printInfo("Enkripsi file tidak diaktifkan.\n");
        encryptionEnabled = false;
    }
    
    Style_setTextColor(YellowBright);
    printf("Anda akan melakukan penyimpanan di ");
    Style_setTextColor(CyanBright);
    printf("%s.\n\n", folderName);
    Style_resetStyle();
    printInfo("Mohon tunggu...\n");
    printInfo("1...\n2...\n3...\n\n");

    saveSecurity(folderName);
    saveUser(folderName);
    saveSubgroddit(folderName);
    savePost(folderName);
    saveComment(folderName);
    saveVoting(folderName);
    saveSocial(folderName);
    saveBadwords(folderName);

    printSuccess("Data berhasil disimpan ke folder '");
    Style_setTextColor(CyanBright);
    printf("%s", folderName);
    Style_setTextColor(GreenBright);
    printf("'!\n\n");
    Style_resetStyle();
}
