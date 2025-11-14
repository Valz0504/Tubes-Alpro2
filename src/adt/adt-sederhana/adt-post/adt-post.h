#include <stdio.h>
#include "adt-user/adt-user.h"

typedef struct
{
    char post_id[MAX_ID];
    char subgrodit_id[MAX_ID];
    char author_id[MAX_ID];
    char title[MAX_LENGTH];
    char* content;
    dateTime created_at;
    int upvotes;
    int downvotes;
}post;

#define PostId(p)          (p).post_id
#define SubgroditIdPost(p) (p).subgrodit_id
#define AuthorId(p)        (p).author_id
#define Title(p)           (p).title
#define Content(p)         (p).content
#define CreatedAtPost(p)   (p).created_at
#define Upvotes(p)         (p).upvotes
#define Downvotes(p)       (p).downvotes

post createPost(const char* post_id, const char* subgrodit_id, const char* author_id, const char* title, const char* content, dateTime created_at);