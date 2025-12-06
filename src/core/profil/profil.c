#include "core/profil/profil.h"
#include "utils/style/style.h"

// Helper function untuk menghitung jumlah comment dari user (rekursif untuk tree)
int countCommentsInTree(TreeComment *tree, const char *userId) {
    if (tree == NULL) return 0;
    
    int count = 0;
    Comment comment = TreeComment_getValue(*tree);
    
    // Cek apakah comment ini milik userId
    if (strCompare(comment.author_id, userId) == 0) {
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
        if (strCompare(post.author_id, userId) == 0) {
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
        if (strCompare(post.author_id, userId) == 0) {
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

    Style_setTextColorRGB(255, 199, 95);
    Style_setBold(true);
    printf("   _ (`-.  _  .-')                                              ('-.   \n");
    printf("  ( (OO  )( \\( -O )                                           _(  OO)  \n");
    printf(" _.`     \\ ,------.  .-'),-----.    ,------.,-.-')  ,--.     (,------. \n");
    printf("(__...--'' |   /`. '( OO'  .-.  '('-| _.---'|  |OO) |  |.-')  |  .---' \n");
    printf(" |  /  | | |  /  | |/   |  | |  |(OO|(_\\    |  |  \\ |  | OO ) |  |     \n");
    printf(" |  |_.' | |  |_.' |\\_) |  |\\|  |/  |  '--. |  |(_/ |  |`-' |(|  '--.  \n");
    printf(" |  .___.' |  .  '.'  \\ |  | |  |\\_)|  .--',|  |_.'(|  '---.' |  .--'  \n");
    printf(" |  |      |  |\\  \\    `'  '-'  '  \\|  |_)(_|  |    |      |  |  `---. \n");
    printf(" `--'      `--' '--'     `-----'    `--'    `--'    `------'  `------' \n");
    Style_resetStyle();

    Style_setTextColor(YellowBright);
    printf("\nUSER PROFILE : ");
    Style_setTextColor(CyanBright);
    printf("%s\n", user.username);
    Style_setTextColor(YellowBright);
    printf("----------------------------\n");
    Style_resetStyle();

    Style_setTextColor(MagentaBright);
    printf("ID              : ");
    Style_setTextColor(CyanBright);
    printf("%s\n", user.user_id);
    Style_setTextColor(MagentaBright);
    printf("Karma           : ");
    Style_setTextColor(GreenBright);
    printf("%d\n", user.karma);
    Style_setTextColor(MagentaBright);
    printf("account Created : ");
    Style_setTextColor(CyanBright);
    printf("%s\n", dateTimeToString(user.created_at));
    Style_setTextColor(MagentaBright);
    printf("Post            : ");
    Style_setTextColor(GreenBright);
    printf("%d\n", postCount);
    Style_setTextColor(MagentaBright);
    printf("Comments        : ");
    Style_setTextColor(GreenBright);
    printf("%d\n", commentCount);
    Style_setTextColor(MagentaBright);
    printf("Followers       : ");
    Style_setTextColor(GreenBright);
    printf("%d\n", followerCount);
    Style_setTextColor(MagentaBright);
    printf("Following       : ");
    Style_setTextColor(GreenBright);
    printf("%d\n\n", followingCount);
    Style_resetStyle();
    
    // Cek apakah user aktif mengikuti user yang sedang dilihat
    if (!strIsEmpty(activeUserId) && strCompare(activeUserId, user.user_id) != 0) {
        if (GraphSocial_hasEdge(globalGraphSocial, createSocial(activeUserId, user.user_id))) {
            printf("Anda mengikuti pengguna ini\n");
        }
    }
    
    // Tampilkan 3 post terbaru
    Style_setTextColor(YellowBright);
    printf("\nPost Terbaru:\n");
    Style_resetStyle();
    Post recentPosts[3];
    int recentCount = 0;
    getRecentPosts(user.user_id, recentPosts, &recentCount);
    
    if (recentCount > 0) {
        for (int i = 0; i < recentCount; i++) {
            Style_setTextColor(GreenBright);
            printf("%d.\n ", i + 1);
            Style_resetStyle();
            showPost(recentPosts[i]);
            Style_setTextColor(YellowBright);
            printf("----------------------------\n");
            Style_resetStyle();
        }
    } else {
        Style_setTextColor(YellowBright);
        printf("Belum ada post.\n");
        Style_resetStyle();
    }
}

void showPost(Post post){
    int idSub = LinkedListSubgrodit_findIndexById(globalListSubgroddit, post.subgrodit_id);
    Subgrodit subgroddit = LinkedListSubgrodit_getElement(globalListSubgroddit, idSub);
    Style_setTextColor(YellowBright);
    printf("----- ");
    Style_setTextColor(CyanBright);
    printf("%s", post.title);
    Style_setTextColor(GreenBright);
    printf(" (%d↑)", post.upvotes);
    Style_setTextColor(YellowBright);
    printf(" -----\n");

    Style_setTextColor(MagentaBright);
    printf("Subgroddit : ");
    Style_setTextColor(CyanBright);
    printf("%s\n", subgroddit.nama);

    Style_setTextColor(MagentaBright);
    printf("Author : ");
    Style_setTextColor(CyanBright);
    printf("%s\n", post.author_id);

    Style_setTextColor(MagentaBright);
    printf("Created at : ");
    Style_setTextColor(CyanBright);
    printf("%s\n", dateTimeToString(post.created_at));
    Style_resetStyle();
}

void showList(LinkedListStr list){
    int len = LinkedListStr_length(list);
    for (int i = 0; i < len; i++){
        char* id = LinkedListStr_getElement(list, i);
        int idx = LinkedListUser_findIndexById(globalListUser, id);
        if (idx != -1){
            User user = LinkedListUser_getElement(globalListUser, idx);
            Style_setTextColor(GreenBright);
            printf("%d. ", i+1);
            Style_setTextColor(CyanBright);
            printf("%s ", user.username);
            Style_setTextColor(MagentaBright);
            printf("(ID: %s)\n", user.user_id);
            Style_resetStyle();
        }
    }
}

void validasiProfil(LinkedListUser listUser, Word username){
    if (strIsEmpty(activeUserId)){
        Style_setTextColor(RedBright);
        printf("Anda harus login terlebih dahulu untuk mengakses profil\n");
        Style_resetStyle();
        return;
    }
    char* usernameStr = wordToString(username);
    if (LinkedListUser_findIndexByUsername(listUser, usernameStr) == -1){
        Style_setTextColor(RedBright);
        printf("Pengguna dengan username ");
        Style_setTextColor(CyanBright);
        printf("%s", usernameStr);
        Style_setTextColor(RedBright);
        printf(" tidak ditemukan\n");
        Style_resetStyle();
    }else{
        int idx = LinkedListUser_findIndexByUsername(listUser, usernameStr);
        User user = LinkedListUser_getElement(listUser, idx);
        showProfil(user);
    }
    
}
