#ifndef PROFIL_H
#define PROFIL_H

#include <stdio.h>
#include "adt/linked-list/linked-list-user.h"
#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-social.h"
#include "adt/mesin-abstrak/mesinkata.h"
#include "adt/boolean.h"
#include "adt/mesin-abstrak/config.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include "adt/graph/graph-social.h"
#include "adt/social/social.h"

/***************** HELPER FUNCTIONS *****************/

/**
 * Count the number of comments from a specific user in a comment tree recursively.
 * This function traverses the tree and all its children to count comments
 * authored by the specified user.
 *
 * @param tree pointer to the comment tree to search
 * @param userId the user ID to match against comment authors
 * @return the total number of comments by the user in this tree and its children
 */
int countCommentsInTree(TreeComment *tree, const char *userId);

/**
 * Count the total number of comments from a specific user across all posts.
 * This function iterates through globalListTreeComment and counts all comments
 * (including nested replies) authored by the specified user.
 *
 * @param userId the user ID to count comments for
 * @return the total number of comments by the user across all posts
 */
int countUserComments(const char *userId);

/**
 * Count the total number of posts created by a specific user.
 * This function iterates through globalListPost and counts all posts
 * where the author_id matches the specified userId.
 *
 * @param userId the user ID to count posts for
 * @return the total number of posts created by the user
 */
int countUserPosts(const char *userId);

/**
 * Get the 3 most recent posts from a specific user.
 * This function searches globalListPost from the most recent posts
 * and collects up to 3 posts created by the specified user.
 *
 * @param userId the user ID to get posts for
 * @param recentPosts array to store the recent posts (must be size 3 or larger)
 * @param count pointer to store the actual number of posts found (0-3)
 */
void getRecentPosts(const char *userId, Post recentPosts[], int *count);

/***************** DISPLAY FUNCTIONS *****************/

/**
 * Display a complete user profile including statistics and recent posts.
 * Shows user information, post count, comment count, followers, following,
 * follow status (if viewing another user's profile), and up to 3 recent posts.
 *
 * @param user the User object to display
 */
void showProfil(User user);

/**
 * Display information about a single post.
 * Shows the post title, upvotes, subgroddit name, author ID, and creation date.
 *
 * @param post the Post object to display
 */
void showPost(Post post);

/**
 * Display a list of user IDs with their usernames.
 * Iterates through a LinkedListStr of user IDs and displays each user's
 * username and ID in a numbered list format.
 *
 * @param list the LinkedListStr containing user IDs to display
 */
void showList(LinkedListStr list);

/**
 * Validate and display a user profile by username.
 * Checks if user is logged in, searches for the username in the user list,
 * and displays the profile if found. Shows appropriate error messages
 * if user is not logged in or username is not found.
 *
 * @param listUser the LinkedListUser containing all users
 * @param username the Word containing the username to search for
 */
void validasiProfil(LinkedListUser listUser, Word username);

#endif