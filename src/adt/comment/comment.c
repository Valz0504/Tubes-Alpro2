#include "adt/comment/comment.h"

Comment createComment(int comment_id, const char *post_id, const char *author_id, int parent_comment_id, const char *content)
{
    Comment c;
    CommentId(c) = comment_id;
    strNCopy(PostIdComment(c), post_id, MAX_ID);
    strNCopy(AuthorIdComment(c), author_id, MAX_ID);
    ParentCommentId(c) = parent_comment_id;
    sprintf(c.content, "%s", content);
    UpvotesComment(c) = 0;
    DownvotesComment(c) = 0;
    return c;
}