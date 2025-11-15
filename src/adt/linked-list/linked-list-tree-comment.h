#ifndef LINKEDLISTTREECOMMENT_H
#define LINKEDLISTTREECOMMENT_H

#include "adt/boolean.h"
#include "adt/tree/tree-comment.h"
#include <stdlib.h>

typedef struct LinkedListTreeCommentNode {
    TreeComment value;
    struct LinkedListTreeCommentNode *next;
    struct LinkedListTreeCommentNode *prev;
} LinkedListTreeCommentNode;

typedef struct LinkedListTreeComment {
    int length;
    LinkedListTreeCommentNode *front;
    LinkedListTreeCommentNode *back;
} LinkedListTreeComment;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListTreeComment LinkedListTreeComment_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListTreeComment_free(LinkedListTreeComment *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListTreeComment_isEmpty(LinkedListTreeComment list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
TreeComment LinkedListTreeComment_front(LinkedListTreeComment list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
TreeComment LinkedListTreeComment_back(LinkedListTreeComment list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListTreeComment_length(LinkedListTreeComment list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
TreeComment LinkedListTreeComment_getElement(LinkedListTreeComment list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
TreeComment *LinkedListTreeComment_getElementPointer(LinkedListTreeComment list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 */
void LinkedListTreeComment_setElement(LinkedListTreeComment list, int i, TreeComment value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListTreeComment_pushFront(LinkedListTreeComment *list, TreeComment value);

/**
 * Remove the first element of the list
 */
void LinkedListTreeComment_popFront(LinkedListTreeComment *list);

/**
 * Add an element as last element of the list
 */
void LinkedListTreeComment_pushBack(LinkedListTreeComment *list, TreeComment value);

/**
 * Remove the last element of the list
 */
void LinkedListTreeComment_popBack(LinkedListTreeComment *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListTreeComment_insert(LinkedListTreeComment *list, int i, TreeComment value);

/**
 * Remove the i-th element of the list
 */
void LinkedListTreeComment_remove(LinkedListTreeComment *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Get the first occurrence of a value with corresponding id from the list
 *
 * @return the index of value or -1 if not found
 */
int LinkedListTreeComment_findIndexById(LinkedListTreeComment list, int id);

/**
 * Get the pointer to tree-comment with the id from the list
 *
 * @return the pointer to tree-comment with the id or NULL if not found
 */
TreeComment *LinkedListTreeComment_findTreeById(LinkedListTreeComment list, int id);

#endif