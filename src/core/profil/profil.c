#include "core/profil/profil.h"

// Helper function untuk menghitung jumlah comment dari user (rekursif untuk tree)
int countCommentsInTree(TreeComment *tree, const char *userId) {
    if (tree == NULL) return 0;
    
    int count = 0;
    Comment comment = TreeComment_getValue(*tree);
    
    // Cek apakah comment ini milik userId
    if (strCompare(comment.author_id, userId)) {
        count++;
    }
    
    // Iterasi children
    if (tree->children != NULL) {
        int childrenCount = LinkedListTreeComment_length(*(tree->children));
        for (int i = 0; i < childrenCount; i++) {
            TreeComment childTree = LinkedListTreeComment_getElement(*(tree->children), i);
            count += countCommentsInTree(&childTree, userId);
        }
    }
    
    return count;
}

// Menghitung total comments dari user di semua post
int countUserComments(const char *userId) {
    int totalComments = 0;
    int treeCount = LinkedListTreeComment_length(globalListTreeComment);
    
    for (int i = 0; i < treeCount; i++) {
        TreeComment tree = LinkedListTreeComment_getElement(globalListTreeComment, i);
        totalComments += countCommentsInTree(&tree, userId);
    }
    
    return totalComments;
}

// Menghitung jumlah post dari user
int countUserPosts(const char *userId) {
    int postCount = 0;
    int totalPosts = LinkedListPost_length(globalListPost);
    
    for (int i = 0; i < totalPosts; i++) {
        Post post = LinkedListPost_getElement(globalListPost, i);
        if (strCompare(post.author_id, userId)) {
            postCount++;
        }
    }
    
    return postCount;
}

// Mendapatkan 3 post terbaru dari user
void getRecentPosts(const char *userId, Post recentPosts[], int *count) {
    *count = 0;
    int totalPosts = LinkedListPost_length(globalListPost);
    
    // Iterasi dari belakang untuk mendapat post terbaru
    for (int i = totalPosts - 1; i >= 0 && *count < 3; i--) {
        Post post = LinkedListPost_getElement(globalListPost, i);
        if (strCompare(post.author_id, userId)) {
            recentPosts[*count] = post;
            (*count)++;
        }
    }
}

void showProfil(User user){
    // Hitung statistik
    int postCount = countUserPosts(user.user_id);
    int commentCount = countUserComments(user.user_id);
    
    // Dapatkan followers dan following
    LinkedListStr *followers = GraphSocial_getFollowers(globalGraphSocial, user.user_id);
    LinkedListStr *followings = GraphSocial_getFollowings(globalGraphSocial, user.user_id);
    
    int followerCount = (followers != NULL) ? LinkedListStr_length(*followers) : 0;
    int followingCount = (followings != NULL) ? LinkedListStr_length(*followings) : 0;
    
    printf("\nUSER PROFILE : %s\n", user.username);
    printf("----------------------------\n");
    printf("ID              : %s\n", user.user_id);
    printf("Karma           : %d\n", user.karma);
    printf("account Created : %s\n", dateTimeToString(user.created_at));
    printf("Post            : %d\n", postCount);
    printf("Comments        : %d\n", commentCount);
    printf("Followers       : %d\n", followerCount);
    printf("Following       : %d\n\n", followingCount);
    
    // Cek apakah user aktif mengikuti user yang sedang dilihat
    if (!strIsEmpty(activeUserId) && !strCompare(activeUserId, user.user_id)) {
        if (GraphSocial_hasEdge(globalGraphSocial, createSocial(activeUserId, user.user_id))) {
            printf("Anda mengikuti pengguna ini\n");
        }
    }
    
    // Tampilkan 3 post terbaru
    printf("\nPost Terbaru:\n");
    Post recentPosts[3];
    int recentCount = 0;
    getRecentPosts(user.user_id, recentPosts, &recentCount);
    
    if (recentCount > 0) {
        for (int i = 0; i < recentCount; i++) {
            printf("%d.\n ", i + 1);
            showPost(recentPosts[i]);
            printf("----------------------------\n");
        }
    } else {
        printf("Belum ada post.\n");
    }
}

void showPost(Post post){
    int idSub = LinkedListSubgrodit_findIndexById(globalListSubgroddit, post.subgrodit_id);
    Subgrodit subgroddit = LinkedListSubgrodit_getElement(globalListSubgroddit, idSub);
    printf("----- %s(%d↑) -----\n", post.title, post.upvotes);
    printf("Subgroddit : %s\n", subgroddit.nama);
    printf("Author : %s\n", post.author_id);
    printf("Created at : %s\n", dateTimeToString(post.created_at));
}

void showList(LinkedListStr list){
    int len = LinkedListStr_length(list);
    for (int i = 0; i < len; i++){
        char* id = LinkedListStr_getElement(list, i);
        int idx = LinkedListUser_findIndexById(globalListUser, id);
        if (idx != -1){
            User user = LinkedListUser_getElement(globalListUser, idx);
            printf("%d. %s (ID: %s)\n", i+1, user.username, user.user_id);
        }
    }
}

void validasiProfil(LinkedListUser listUser, Word username){
    if (strIsEmpty(activeUserId)){
        printf("Anda harus login terlebih dahulu untuk mengakses profil\n");
        return;
    }
    char* usernameStr = wordToString(username);
    if (LinkedListUser_findIndexByUsername(listUser, usernameStr) == -1){
        printf("Pengguna dengan username %s tidak ditemukan\n", usernameStr);
    }else{
        int idx = LinkedListUser_findIndexByUsername(listUser, usernameStr);
        User user = LinkedListUser_getElement(listUser, idx);
        showProfil(user);
    }
    
}