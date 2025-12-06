#ifndef VOTEMANAGER_H
#define VOTEMANAGER_H

#include "adt/linked-list/linked-list-voting.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/linked-list/linked-list-post.h"
#include <stdio.h>
#include "utils/string/string.h"


void upvotePost(LinkedListVoting *votes, int user_id, const char *post_id, LinkedListUser* users, LinkedListPost *posts);
void downvotePost(LinkedListVoting *votes, int user_id, const char *post_id, LinkedListUser* users, LinkedListPost *posts);
void undovotePost(LinkedListVoting *votes, int user_id, const char *post_id, LinkedListUser* users, LinkedListPost *posts);

void upvoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser* users, LinkedListPost *posts);
void downvoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser* users, LinkedListPost *posts);
void undovoteComment(LinkedListVoting *votes, int user_id, int comment_id, const char* post_id, LinkedListUser* users, LinkedListPost *posts);
char* changeIntUserToString(int userIntId);
int changeStringUserToInteger(const char *userIdStr);
void changeIntegerUserToString(int userIntId, char *buffer);
void increaseUserKarma(LinkedListUser *users, const char* user_id, int delta);
void decreaseUserKarma(LinkedListUser *users, const char* user_id, int delta);


#endif