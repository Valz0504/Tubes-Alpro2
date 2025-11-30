#include "core/profil/profil.h"

void showProfil(User user){
    printf("USER PROFILE : %s\n", user.username);
    printf("----------------------------");
    printf("ID : %s\n", user.user_id);
    printf("Karma : %d\n", user.karma);
    printf("account Created:");
    printf("\n");//display date time (soon)
    printf("Post : \n");
    printf("Comment : \n");
    printf("Followers : \n");
    printf("Following : \n");
}

void showPost(Post post){
    (void)post;
}

void validasiProfil(LinkedListUser listUser, Word username){
    if (LinkedListUser_findIndexByUsername(listUser, username.TabWord) == -1){
        printf("User tidak ditemukan");
    }else{
        int idx = LinkedListUser_findIndexByUsername(listUser, username.TabWord);
        User user = LinkedListUser_getElement(listUser, idx);
        showProfil(user);
    }
    
}