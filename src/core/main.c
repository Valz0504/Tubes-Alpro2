#include <stdio.h>
#include "vote-manager.h"
#include "adt/user/user.h"

int main() {
    /* 1. Inisialisasi list */
    LinkedListUser users = LinkedListUser_new();
    LinkedListPost posts = LinkedListPost_new();
    LinkedListVoting votes = LinkedListVoting_new();

    /* 2. Tambahkan user */
    LinkedListUser_pushBack(&users, createUser("USER1", "Alice", "pass", 0, getCurrentTime()));
    LinkedListUser_pushBack(&users, createUser("USER2", "Bob",   "pass", 0, getCurrentTime()));

    /* 3. Tambahkan post (author = USER1) */
    Post p = createPost("POST123", "S001", "USER1", "Ini postingan", getCurrentTime());
    LinkedListPost_pushBack(&posts, p);

    /* 4. User USER2 melakukan upvote pada post */
    printf("=== TEST: USER2 upvote POST123 ===\n");
    upvotePost(&votes, 2, "POST123", votes, users, posts);

    /* 5. Cek hasil */
    Post *pp = LinkedListPost_findPointerById(posts, "POST123");
    User *author = LinkedListUser_findPointerById(users, "USER1");

    printf("Upvote post sekarang: %d\n", pp->upvotes);
    printf("Karma author sekarang: %d\n", author->karma);

    /* 6. Pastikan perubahan benar */
    if (pp->upvotes == 1 && author->karma == 1 && LinkedListVoting_length(votes) == 1) {
        printf(">>> TEST BERHASIL ✔\n");
    } else {
        printf(">>> TEST GAGAL ✖\n");
    }

    return 0;
}
