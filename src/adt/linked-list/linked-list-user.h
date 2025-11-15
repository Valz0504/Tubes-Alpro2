#ifndef LINKEDLISTUSER_H
#define LINKEDLISTUSER_H

#include "adt/boolean.h"
#include "adt/user/user.h"
#include <stdlib.h>

typedef struct LinkedListUserNode {
    User value;
    struct LinkedListUserNode *next;
    struct LinkedListUserNode *prev;
} LinkedListUserNode;

typedef struct LinkedListUser {
    int length;
    LinkedListUserNode *front;
    LinkedListUserNode *back;
} LinkedListUser;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListUser LinkedListUser_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListUser_free(LinkedListUser *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListUser_isEmpty(LinkedListUser list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
User LinkedListUser_front(LinkedListUser list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
User LinkedListUser_back(LinkedListUser list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListUser_length(LinkedListUser list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
User LinkedListUser_getElement(LinkedListUser list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
User *LinkedListUser_getElementPointer(LinkedListUser list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 */
void LinkedListUser_setElement(LinkedListUser list, int i, User value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListUser_pushFront(LinkedListUser *list, User value);

/**
 * Remove the first element of the list
 */
void LinkedListUser_popFront(LinkedListUser *list);

/**
 * Add an element as last element of the list
 */
void LinkedListUser_pushBack(LinkedListUser *list, User value);

/**
 * Remove the last element of the list
 */
void LinkedListUser_popBack(LinkedListUser *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListUser_insert(LinkedListUser *list, int i, User value);

/**
 * Remove the i-th element of the list
 */
void LinkedListUser_remove(LinkedListUser *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Get the index of first occurrence of an id from the list
 *
 * @return the index of the id or -1 if not found
 */
int LinkedListUser_findIndexById(LinkedListUser list, const char *id);

/**
 * Get the pointer to user with the id from the list
 *
 * @return the pointer to user with the id or NULL if not found
 */
User *LinkedListUser_findPointerById(LinkedListUser list, const char *id);

/**
 * Get the index of first occurrence of an username from the list
 *
 * @return the index of the username or -1 if not found
 */
int LinkedListUser_findIndexByUsername(LinkedListUser list, const char *username);

/**
 * Get the pointer to user with the username from the list
 *
 * @return the pointer to user with the username or NULL if not found
 */
User *LinkedListUser_findPointerByUsername(LinkedListUser list, const char *username);

#endif