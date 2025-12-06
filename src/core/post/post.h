#ifndef POST_H
#define POST_H

#include "adt/tree/tree-comment.h"
#include "adt/user/user.h"
#include "utils/string/string.h"
#include <stdio.h>
#include "adt/mesin-abstrak/mesinkata.h"

#ifndef MAX_CONTENT_LENGTH
#define MAX_CONTENT_LENGTH 1024
#endif

typedef struct
{
    char post_id[MAX_ID+1];
    char subgrodit_id[MAX_ID+1];
    char author_id[MAX_ID+1];
    char title[MAX_LENGTH+1];
    char content[MAX_CONTENT_LENGTH+1];
    DateTime created_at;
    int upvotes;
    int downvotes;
    TreeComment comments;
} Post;

#define PostId(p) (p).post_id
#define SubgroditIdPost(p) (p).subgrodit_id
#define AuthorId(p) (p).author_id
#define Title(p) (p).title
#define Content(p) (p).content
#define CreatedAtPost(p) (p).created_at
#define Upvotes(p) (p).upvotes
#define Downvotes(p) (p).downvotes
#define Comments(p) (p).comments

Post createPost(const char *post_id, const char *subgrodit_id, const char *author_id, const char *title, const char *content, DateTime created_at);

void inputContent(char *outputBuffer);

void runPost();

void runViewPost(Word wPostID);

void runDeletePost(Word wPostID);

#endif
