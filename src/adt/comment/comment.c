#include "adt/comment/comment.h"

comment createComment(int comment_id, const char* post_id, const char* author_id, int parent_comment_id, const char* content)
{
    comment c;
    CommentId(c) = comment_id;
    snprintf(PostIdComment(c), MAX_ID, "%s", post_id);
    snprintf(AuthorIdComment(c), MAX_ID, "%s", author_id);
    ParentCommentId(c) = parent_comment_id;
    c.content = strdup(content);
    UpvotesComment(c) = 0;
    DownvotesComment(c) = 0;
    return c;
}