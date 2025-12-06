#ifndef COMMENTMANAGER_H
#define COMMENTMANAGER_H

#include "adt/tree/tree-comment.h"
#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/linked-list/linked-list-comment.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include "adt/linked-list/linked-list-voting.h"
#include "adt/mesin-abstrak/config.h"

void commentOnPost(const char* author_id, const char* post_id, const char* content, int parent_comment_id, LinkedListPost* posts);
void deleteComment(const char* post_id, int comment_id, const char* author_id, LinkedListPost* posts, LinkedListUser* users, LinkedListVoting* votes);
void TreeComment_print(TreeComment *node, int depth, int isLast, LinkedListUser users); 
void printPostComments(Post *post, LinkedListUser users);

// Managing karma and votes when deleting comments/posts
void refundKarmaCommentSubtree(TreeComment *node, LinkedListUser *users, LinkedListVoting *votes);
void Voting_removeAllForCommentId(LinkedListVoting *votes, int comment_id);
void Voting_removeAllForPost(LinkedListVoting *votes, const char *post_id);
void refundKarmaAndRemoveVotesCommentSubtree(TreeComment *node, LinkedListUser *users, LinkedListVoting *votes);
void refundKarmaForPost(Post *p, LinkedListUser *users);



#endif