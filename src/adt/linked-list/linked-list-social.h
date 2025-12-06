#ifndef LINKEDLISTSOCIAL_H
#define LINKEDLISTSOCIAL_H

#include "adt/boolean.h"
#include "adt/social/social.h"
#include <stdlib.h>

typedef struct LinkedListSocialNode {
    Social value;
    struct LinkedListSocialNode *next;
    struct LinkedListSocialNode *prev;
} LinkedListSocialNode;

typedef struct LinkedListSocial {
    int length;
    LinkedListSocialNode *front;
    LinkedListSocialNode *back;
} LinkedListSocial;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListSocial LinkedListSocial_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListSocial_free(LinkedListSocial *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListSocial_isEmpty(LinkedListSocial list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
Social LinkedListSocial_front(LinkedListSocial list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
Social LinkedListSocial_back(LinkedListSocial list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListSocial_length(LinkedListSocial list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
Social LinkedListSocial_getElement(LinkedListSocial list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
Social *LinkedListSocial_getElementPointer(LinkedListSocial list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 */
void LinkedListSocial_setElement(LinkedListSocial list, int i, Social value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListSocial_pushFront(LinkedListSocial *list, Social value);

/**
 * Remove the first element of the list
 */
void LinkedListSocial_popFront(LinkedListSocial *list);

/**
 * Add an element as last element of the list
 */
void LinkedListSocial_pushBack(LinkedListSocial *list, Social value);

/**
 * Remove the last element of the list
 */
void LinkedListSocial_popBack(LinkedListSocial *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListSocial_insert(LinkedListSocial *list, int i, Social value);

/**
 * Remove the i-th element of the list
 */
void LinkedListSocial_remove(LinkedListSocial *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Get the index of first occurrence of a value from the list
 *
 * @return the index of the value or -1 if not found
 */
int LinkedListSocial_findIndex(LinkedListSocial list, Social social);

#endif