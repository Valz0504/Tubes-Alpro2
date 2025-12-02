#ifndef LINKEDLISTPOST_H
#define LINKEDLISTPOST_H

#include "adt/boolean.h"
#include "core/post/post.h"
#include <stdlib.h>

typedef struct LinkedListPostNode {
    Post value;
    struct LinkedListPostNode *next;
    struct LinkedListPostNode *prev;
} LinkedListPostNode;

typedef struct LinkedListPost {
    int length;
    LinkedListPostNode *front;
    LinkedListPostNode *back;
} LinkedListPost;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListPost LinkedListPost_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListPost_free(LinkedListPost *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListPost_isEmpty(LinkedListPost list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
Post LinkedListPost_front(LinkedListPost list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
Post LinkedListPost_back(LinkedListPost list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListPost_length(LinkedListPost list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
Post LinkedListPost_getElement(LinkedListPost list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
Post *LinkedListPost_getElementPointer(LinkedListPost list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 */
void LinkedListPost_setElement(LinkedListPost list, int i, Post value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListPost_pushFront(LinkedListPost *list, Post value);

/**
 * Remove the first element of the list
 */
void LinkedListPost_popFront(LinkedListPost *list);

/**
 * Add an element as last element of the list
 */
void LinkedListPost_pushBack(LinkedListPost *list, Post value);

/**
 * Remove the last element of the list
 */
void LinkedListPost_popBack(LinkedListPost *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListPost_insert(LinkedListPost *list, int i, Post value);

/**
 * Remove the i-th element of the list
 */
void LinkedListPost_remove(LinkedListPost *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Get the index of first occurrence of an id from the list
 *
 * @return the index of the id or -1 if not found
 */
int LinkedListPost_findIndexById(LinkedListPost list, const char *id);

/**
 * Get the pointer to post with the id from the list
 *
 * @return the pointer to post with the id or NULL if not found
 */
Post *LinkedListPost_findPointerById(LinkedListPost list, const char *id);

/**
 * Get the pointer to post with the title from the list
 *
 * @return the pointer to post with the title or NULL if not found
 */
Post *LinkedListPost_findPointerByTitle(LinkedListPost list, const char *title);

#endif