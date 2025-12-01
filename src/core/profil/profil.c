#include "core/profil/profil.h"

void showProfil(User user){
    printf("\nUSER PROFILE : %s\n", user.username);
    printf("----------------------------\n");
    printf("ID              : %s\n", user.user_id);
    printf("Karma           : %d\n", user.karma);
    printf("account Created : %s\n", dateTimeToString(user.created_at));
    printf("Post            : %d\n", LinkedListStr_length(user.post));
    printf("Comments        : %d\n", user.comment_count);
    printf("Followers       : %d\n", LinkedListStr_length(user.follower));
    printf("Following       : %d\n\n", LinkedListStr_length(user.following));
    int idxFollowing = LinkedListStr_findIndex(user.follower, activeUserId);
    if(idxFollowing != -1){
        printf("Anda mengikuti pengguna ini\n");
    }
    printf("\nPost Terbaru:\n");
    if (LinkedListStr_length(user.post) > 0)
    {
        int max = 3;
        if (LinkedListStr_length(user.post) < 3)
        {
            max = LinkedListStr_length(user.post);
        }

        for (int i = 0; i < max; i++)
        {
            char* postIDStr = LinkedListStr_getElement(user.post, LinkedListStr_length(user.post) - 1 - i);
            int postIdx = LinkedListPost_findIndexById(globalListPost, postIDStr);
            if (postIdx != -1)
            {
                Post p = LinkedListPost_getElement(globalListPost, postIdx);
                printf("%d.\n ", i + 1);
                showPost(p);
                printf("----------------------------\n");
            }
        }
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