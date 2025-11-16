#ifndef POST_H
#define POST_H
#include <stdio.h>
#include <string.h>
#include "adt/user/user.h"
#include "adt/tree/tree-comment.h"


typedef struct
{
    char post_id[MAX_ID];
    char subgrodit_id[MAX_ID];
    char author_id[MAX_ID];
    char title[MAX_LENGTH];
    char* content;
    DateTime created_at;
    int upvotes;
    int downvotes;

    TreeComment comments;
}Post;

#define PostId(p)          (p).post_id
#define SubgroditIdPost(p) (p).subgrodit_id
#define AuthorId(p)        (p).author_id
#define Title(p)           (p).title
#define Content(p)         (p).content
#define CreatedAtPost(p)   (p).created_at
#define Upvotes(p)         (p).upvotes
#define Downvotes(p)       (p).downvotes
#define Comments(p)        (p).comments

Post createPost(const char* post_id, const char* subgrodit_id, const char* author_id, const char* title, const char* content, DateTime created_at);

#endif