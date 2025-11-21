#include "adt/post/post.h"

Post createPost(const char *post_id, const char *subgrodit_id, const char *author_id, const char *title, const char *content, DateTime created_at)
{
    Post p;
    strNCopy(PostId(p), post_id, MAX_ID);
    strNCopy(SubgroditIdPost(p), subgrodit_id, MAX_ID);
    strNCopy(AuthorId(p), author_id, MAX_ID);
    strNCopy(Title(p), title, MAX_LENGTH);
    p.content = strDuplicate(content);
    CreatedAtPost(p) = created_at;
    Upvotes(p) = 0;
    Downvotes(p) = 0;
    Comments(p) = TreeComment_create(createComment(-1, post_id, "", -1, "")); // Root comment
    return p;
}