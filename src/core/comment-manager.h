#ifndef COMMENTMANAGER_H
#define COMMENTMANAGER_H

#include "../adt/tree/tree-comment.h"
#include "../adt/linked-list/linked-list-post.h"
#include "../adt/linked-list/linked-list-user.h"
#include "../adt/linked-list/linked-list-comment.h"

void commentOnPost(const char* author_id, const char* post_id, const char* content, int parent_comment_id, LinkedListPost* posts, LinkedListComment* comments);
void deleteComment(TreeComment* comment, const char* post_id, int comment_id, const char* author_id, LinkedListPost* posts, LinkedListComment* comments);
void TreeComment_print(TreeComment *node, int depth, int isLast, LinkedListUser users); 
void printPostComments(Post *post, LinkedListUser users);


#endif