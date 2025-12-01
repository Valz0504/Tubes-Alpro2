#include "core/profil/profil.h"

void showProfil(User user){
    printf("\nUSER PROFILE : %s\n", user.username);
    printf("----------------------------\n");
    printf("ID              : %s\n", user.user_id);
    printf("Karma           : %d\n", user.karma);
    printf("account Created : %s\n", dateTimeToString(user.created_at));
    printf("Post            : %d\n", user.post_count);
    printf("Comment         : %d\n", user.comment_count);
    printf("Followers       : %d\n", user.follower_count);
    printf("Following       : %d\n", user.following_count);
    printf("----------------------------\n\n");
}

void showPost(Post post){
    (void)post;
}
void validasiProfil(LinkedListUser listUser, Word username){
    if (activeUserId == NULL){
        printf("anda harus login terlebih dahulu untuk mengakses profil\n");
        return;
    }
    char* usernameStr = wordToString(username);
    if (LinkedListUser_findIndexByUsername(listUser, usernameStr) == -1){
        printf("pengguna dengan username %s tidak ditemukan\n", usernameStr);
    }else{
        int idx = LinkedListUser_findIndexByUsername(listUser, usernameStr);
        User user = LinkedListUser_getElement(listUser, idx);
        showProfil(user);
    }
    
}