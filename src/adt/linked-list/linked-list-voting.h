#ifndef LINKEDLISTVOTING_H
#define LINKEDLISTVOTING_H

#include "adt/boolean.h"
#include "adt/voting/voting.h"
#include <stdlib.h>

typedef struct LinkedListVotingNode {
    Voting value;
    struct LinkedListVotingNode *next;
    struct LinkedListVotingNode *prev;
} LinkedListVotingNode;

typedef struct LinkedListVoting {
    int length;
    LinkedListVotingNode *front;
    LinkedListVotingNode *back;
} LinkedListVoting;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListVoting LinkedListVoting_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListVoting_free(LinkedListVoting *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListVoting_isEmpty(LinkedListVoting list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
Voting LinkedListVoting_front(LinkedListVoting list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
Voting LinkedListVoting_back(LinkedListVoting list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListVoting_length(LinkedListVoting list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
Voting LinkedListVoting_getElement(LinkedListVoting list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
Voting *LinkedListVoting_getElementPointer(LinkedListVoting list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 */
void LinkedListVoting_setElement(LinkedListVoting list, int i, Voting value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListVoting_pushFront(LinkedListVoting *list, Voting value);

/**
 * Remove the first element of the list
 */
void LinkedListVoting_popFront(LinkedListVoting *list);

/**
 * Add an element as last element of the list
 */
void LinkedListVoting_pushBack(LinkedListVoting *list, Voting value);

/**
 * Remove the last element of the list
 */
void LinkedListVoting_popBack(LinkedListVoting *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListVoting_insert(LinkedListVoting *list, int i, Voting value);

/**
 * Remove the i-th element of the list
 */
void LinkedListVoting_remove(LinkedListVoting *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Change vote type of a user from a specific target
 */
void LinkedListVoting_update(LinkedListVoting *list, int i, const char *new_vote_type);

/**
 * Find voting by user_id and target_id (post)
 */
int LinkedListVoting_findPostTarget(LinkedListVoting list, int user_id, const char* targetType, const char *target_id);

/**
 * Find voting by user_id and target_id (comment)
 */
int LinkedListVoting_findCommentTarget(LinkedListVoting list, int user_id, const char* targetType, int target_id);



#endif