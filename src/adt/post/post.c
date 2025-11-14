#include "adt/post/post.h"

post createPost(const char* post_id, const char* subgrodit_id, const char* author_id, const char* title, const char* content, dateTime created_at)
{
    post p;
    snprintf(PostId(p), MAX_ID, "%s", post_id);
    snprintf(SubgroditIdPost(p), MAX_ID, "%s", subgrodit_id);
    snprintf(AuthorId(p), MAX_ID, "%s", author_id);
    snprintf(Title(p), MAX_LENGTH, "%s", title);
    p.content = strdup(content);
    CreatedAtPost(p) = created_at;
    Upvotes(p) = 0;
    Downvotes(p) = 0;
    return p;
}