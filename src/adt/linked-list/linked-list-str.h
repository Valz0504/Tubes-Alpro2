#ifndef LINKEDLISTSTR_H
#define LINKEDLISTSTR_H

#include "adt/boolean.h"
#include "adt/macro.h"
#include <stdlib.h>

typedef struct LinkedListStrNode {
    char value[MAX_LENGTH+1];
    struct LinkedListStrNode *next;
    struct LinkedListStrNode *prev;
} LinkedListStrNode;

typedef struct LinkedListStr {
    int length;
    LinkedListStrNode *front;
    LinkedListStrNode *back;
} LinkedListStr;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListStr LinkedListStr_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListStr_free(LinkedListStr *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListStr_isEmpty(LinkedListStr list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
char *LinkedListStr_front(LinkedListStr list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
char *LinkedListStr_back(LinkedListStr list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListStr_length(LinkedListStr list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list str
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
const char *LinkedListStr_getElement(LinkedListStr list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list str
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
char *LinkedListStr_getElementPointer(LinkedListStr list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list str
 * @param i index
 */
void LinkedListStr_setElement(LinkedListStr list, int i, const char *value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListStr_pushFront(LinkedListStr *list, const char *value);

/**
 * Remove the first element of the list
 */
void LinkedListStr_popFront(LinkedListStr *list);

/**
 * Add an element as last element of the list
 */
void LinkedListStr_pushBack(LinkedListStr *list, const char *value);

/**
 * Remove the last element of the list
 */
void LinkedListStr_popBack(LinkedListStr *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListStr_insert(LinkedListStr *list, int i, const char *value);

/**
 * Remove the i-th element of the list
 */
void LinkedListStr_remove(LinkedListStr *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Get the first occurrence of a value from the list
 *
 * @return the index of value or -1 if not found
 */
int LinkedListStr_findIndex(LinkedListStr list, const char *value);

#endif