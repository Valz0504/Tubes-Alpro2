#ifndef POST_H
#define POST_H

#include <stdio.h>
#include "adt/datetime/datetime.h"
#include "adt/user/user.h"
#include "adt/subgrodit/subgrodit.h"
#include "adt/mesin-abstrak/mesinkata.h"

#define MAX_CONTENT_LENGTH 1024

typedef struct {
    char post_id[MAX_ID];
    char subgrodit_id[MAX_ID];
    char author_id[MAX_ID];
    char title[MAX_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    DateTime created_at;
    int upvotes;
    int downvotes;
}Post;


#define PostId(p)          (p).post_id
#define SubgroditIdPost(p) (p).subgrodit_id
#define AuthorId(p)        (p).author_id
#define Title(p)           (p).title
#define Content(p)         (p).content
#define CreatedAtPost(p)   (p).created_at
#define Upvotes(p)         (p).upvotes
#define Downvotes(p)       (p).downvotes

Post createPost(const char* post_id, const char* subgrodit_id, const char* author_id, const char* title, const char* content, DateTime created_at);

void inputContent(char *outputBuffer);

void runPost();

#endif
