#include "comment-manager.h"
#include "adt/linked-list/linked-list-tree-comment.h"

void commentOnPost(const char* author_id, const char* post_id, const char* content, int parent_comment_id, LinkedListPost* posts, LinkedListComment* comments){
    // Cek apakah postingan ada
    Post* p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL){
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cek apakah parent_comment_id adalah -1 (komentar langsung pada post)
    if (parent_comment_id == -1){
        // Tambah komentar langsung pada post
        int new_comment_id;
        if (comments->length == 0){
            new_comment_id = 1; // ID komentar baru
        }
        else {
            new_comment_id = LinkedListComment_getElementPointer(*comments, comments->length-1)->comment_id + 1; // ID komentar baru
        }
        
        Comment new_comment = createComment(new_comment_id, post_id, author_id, -1, content);
        LinkedListComment_pushBack(comments, new_comment);        
        TreeComment_addChildValue(&Comments(*p), new_comment);
        
        printf("Komentar berhasil ditambahkan ke post %s.\n", post_id);
    } 
    else { //Reply pada komentar tertentu
        // Cari apakah id komentar parent ada
        TreeComment* parent_tree = TreeComment_findTreeById(&Comments(*p), parent_comment_id);
        if (parent_tree == NULL){
            printf("Komentar dengan ID %d tidak ditemukan pada post %s!\n", parent_comment_id, post_id);
            return;
        }
        // Tambah komentar pada parent_tree
        int new_comment_id;
        if (comments->length == 0){
            new_comment_id = 1; // ID komentar baru
        }
        else {
            new_comment_id = LinkedListComment_getElementPointer(*comments, comments->length-1)->comment_id + 1; // ID komentar baru
        }
        Comment new_comment = createComment(new_comment_id, post_id, author_id, parent_comment_id, content);
        LinkedListComment_pushBack(comments, new_comment);
        TreeComment_addChildValue(parent_tree, new_comment);
        printf("Komentar berhasil ditambahkan ke komentar %d.\n", parent_comment_id);
    }
}

void deleteComment(TreeComment* comment, const char* post_id, int comment_id, const char* author_id, LinkedListPost* posts, LinkedListComment* comments){
    (void)comment;
    // Cek apakah postingan ada
    Post* p = LinkedListPost_findPointerById(*posts, post_id);
    if (p == NULL){
        printf("Post dengan ID %s tidak ditemukan!\n", post_id);
        return;
    }

    // Cek apakah komentar ada
    TreeComment* target_comment = TreeComment_findTreeById(&Comments(*p), comment_id);
    if (target_comment == NULL){
        printf("Komentar dengan ID %d tidak ditemukan pada post %s!\n", comment_id, post_id);
        return;
    }

    // Cek apakah author_id sesuai
    if (strCompare(AuthorIdComment(target_comment->comment), author_id) != 0){
        printf("Anda tidak memiliki izin untuk menghapus komentar ID %d!\n", comment_id);
        return;
    }

    // Hapus komentar
    TreeComment_removeChildTree(&Comments(*p), comment_id);
    LinkedListComment_remove(comments, LinkedListComment_find(*comments, comment_id));
    printf("Komentar dengan ID %d dan semua reply di bawahnya berhasil dihapus dari post %s.\n", comment_id, post_id);

}

void TreeComment_print(TreeComment *node, int depth, int isLast, LinkedListUser users) {
    if (node == NULL) return;

    // Print indentasi
    for (int i = 0; i < depth; i++) {
        printf("%s", (i == depth - 1)
                     ? (isLast ? "|__ " : "|-- ")
                     : "|   ");
    }

    User *author = LinkedListUser_findPointerById(users, node->comment.author_id);

    printf("[%d] (%s): %s\n",
        node->comment.comment_id,
        author ? author->username : node->comment.author_id,
        node->comment.content
    );

    // Print vote info di bawah komentar, bukan sebagai sibling child
    for (int i = 0; i < depth; i++) {
        printf("%s", (i == depth - 1) ? "    " : "│   ");
    }
    printf("   upvotes: %d, downvotes: %d\n",
        node->comment.upvotes,
        node->comment.downvotes
    );

    // Child
    int count = LinkedListTreeComment_length(*node->children);
    int idx = 0;

    for (LinkedListTreeCommentNode *p = node->children->front;
         p != NULL;
         p = p->next)
    {
        int last = (++idx == count);
        TreeComment_print(&p->value, depth + 1, last, users);
    }
}

void printPostComments(Post *post, LinkedListUser users) {

    int childCount = LinkedListTreeComment_length(*post->comments.children);

    int idx = 0;
    for (LinkedListTreeCommentNode *p = post->comments.children->front; p != NULL; p = p->next) {
        idx++;
        int lastChild = (idx == childCount);
        TreeComment_print(&p->value, 0, lastChild, users);
    }
}



