#ifndef COMMENT_H
#define COMMENT_H
#include "adt/user/user.h"
#include "utils/string/string.h"
#include <stdio.h>

#ifndef MAX_CONTENT_LENGTH
#define MAX_CONTENT_LENGTH 1024
#endif

typedef struct
{
    int comment_id;
    char post_id[MAX_ID + 1];
    char author_id[MAX_ID + 1];
    int parent_comment_id;
    char content[MAX_CONTENT_LENGTH + 1];
    int upvotes;
    int downvotes;
} Comment;

#define CommentId(c) (c).comment_id
#define PostIdComment(c) (c).post_id
#define AuthorIdComment(c) (c).author_id
#define ParentCommentId(c) (c).parent_comment_id
#define ContentComment(c) (c).content
#define UpvotesComment(c) (c).upvotes
#define DownvotesComment(c) (c).downvotes

Comment createComment(int comment_id, const char *post_id, const char *author_id, int parent_comment_id, const char *content);

#endif