#ifndef LINKEDLISTCOMMENT_H
#define LINKEDLISTCOMMENT_H

#include "adt/boolean.h"
#include "adt/comment/comment.h"
#include <stdlib.h>

typedef struct LinkedListCommentNode {
    Comment value;
    struct LinkedListCommentNode *next;
    struct LinkedListCommentNode *prev;
} LinkedListCommentNode;

typedef struct LinkedListComment {
    int length;
    LinkedListCommentNode *front;
    LinkedListCommentNode *back;
} LinkedListComment;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListComment LinkedListComment_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListComment_free(LinkedListComment *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListComment_isEmpty(LinkedListComment list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
Comment LinkedListComment_front(LinkedListComment list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
Comment LinkedListComment_back(LinkedListComment list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListComment_length(LinkedListComment list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
Comment LinkedListComment_getElement(LinkedListComment list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
Comment *LinkedListComment_getElementPointer(LinkedListComment list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 */
void LinkedListComment_setElement(LinkedListComment list, int i, Comment value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListComment_pushFront(LinkedListComment *list, Comment value);

/**
 * Remove the first element of the list
 */
void LinkedListComment_popFront(LinkedListComment *list);

/**
 * Add an element as last element of the list
 */
void LinkedListComment_pushBack(LinkedListComment *list, Comment value);

/**
 * Remove the last element of the list
 */
void LinkedListComment_popBack(LinkedListComment *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListComment_insert(LinkedListComment *list, int i, Comment value);

/**
 * Remove the i-th element of the list
 */
void LinkedListComment_remove(LinkedListComment *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Find the index of the comment with corresponding comment_id.
 * Returns -1 if not found.
 */
int LinkedListComment_find(LinkedListComment list, int comment_id);

/**
 * Find the pointer to the comment with corresponding comment_id.
 * Returns NULL if not found.
 */
Comment *LinkedListComment_findPointerById(LinkedListComment list, int comment_id);






#endif