#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "adt/mesin-abstrak/config.h"
#include "utils/string/string.h"

void saveCommentRecursive(FILE *file, TreeComment *tree) {
    if (tree == NULL) return;
    
    Comment c = tree->comment;
    
    if (c.comment_id != -1) {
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
    
    fprintf(file, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");
    
    LinkedListPostNode *node = globalListPost.front;
    while (node != NULL) {
        Post p = node->value;
        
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
    
    fprintf(file, "user_id,username,password,karma,created_at\n");
    
    LinkedListUserNode *node = globalListUser.front;
    while (node != NULL) {
        User u = node->value;
        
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
    
    fprintf(file, "user_id,target_type,target_id,vote_type\n");
    
    LinkedListVotingNode *node = globalListVoting.front;
    while (node != NULL) {
        Voting v = node->value;
        
        if (strcmp(v.target_type, "POST") == 0) {
            fprintf(file, "%s,%s,%s,%s\n",
                v.user_id,
                v.target_type,
                v.target_id.post_id,
                v.vote_type
            );
        } else {
            fprintf(file, "%s,%s,%d,%s\n",
                v.user_id,
                v.target_type,
                v.target_id.comment_id,
                v.vote_type
            );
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
    
    fprintf(file, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");
    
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
    
    fprintf(file, "subgroddit_id,name\n");
    
    LinkedListSubgrodditNode *node = globalListSubgroddit.front;
    while (node != NULL) {
        Subgrodit s = node->value;
        
        fprintf(file, "%s,%s\n",
            s.subgrodit_id,
            s.nama
        );
        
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
    
    fprintf(file, "user_id,following_id\n");
    
    LinkedListSocialNode *node = globalGraphSocial.socialList.front;
    while (node != NULL) {
        Social s = node->value;
        
        fprintf(file, "%s,%s\n",
            s.follower_id,
            s.following_id
        );
        
        node = node->next;
    }
    
    fclose(file);
}

void initSave() 
{
    printf("Masukkan nama folder penyimpanan: ");
    
    STARTWORD(NULL);

    if (currentChar != MARK) {
        printf("Masukan hanya boleh satu kata, ulang kembali inputnya!\n\n");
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
        printf("Belum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n\n", folderName, folderName);
        printf("Mohon tunggu...\n");
        printf("1...\n2...\n3...\n\n");

        char folderPath[256];
        buildDataPath(folderPath, folderName, "");

        int len = strlen(folderPath);
        if (len > 0 && folderPath[len-1] == '/') {
            folderPath[len-1] = '\0';
        }
        
        int check = mkdir(folderPath, 0777);

        if (check == 0) {
            printf("%s sudah berhasil dibuat!\n\n", folderName);
        } else {
            printf("Gagal membuat folder %s.\n\n", folderName);
            return;
        }
    }
    
    printf("Anda akan melakukan penyimpanan di %s.\n\n", folderName);
    printf("Mohon tunggu...\n");
    printf("1...\n2...\n3...\n\n");

    saveUser(folderName);
    saveSubgroddit(folderName);
    savePost(folderName);
    saveComment(folderName);
    saveVoting(folderName);
    saveSocial(folderName);

    printf("Data berhasil disimpan ke folder '%s'!\n\n", folderName);
}
