#ifndef LINKEDLISTINT_H
#define LINKEDLISTINT_H

#include "adt/boolean.h"
#include <stdlib.h>

typedef struct LinkedListIntNode {
    int value;
    struct LinkedListIntNode *next;
    struct LinkedListIntNode *prev;
} LinkedListIntNode;

typedef struct LinkedListInt {
    int length;
    LinkedListIntNode *front;
    LinkedListIntNode *back;
} LinkedListInt;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListInt LinkedListInt_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListInt_free(LinkedListInt *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListInt_isEmpty(LinkedListInt list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
int LinkedListInt_front(LinkedListInt list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
int LinkedListInt_back(LinkedListInt list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListInt_length(LinkedListInt list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
int LinkedListInt_getElement(LinkedListInt list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
int *LinkedListInt_getElementPointer(LinkedListInt list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 */
void LinkedListInt_setElement(LinkedListInt list, int i, int value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListInt_pushFront(LinkedListInt *list, int value);

/**
 * Remove the first element of the list
 */
void LinkedListInt_popFront(LinkedListInt *list);

/**
 * Add an element as last element of the list
 */
void LinkedListInt_pushBack(LinkedListInt *list, int value);

/**
 * Remove the last element of the list
 */
void LinkedListInt_popBack(LinkedListInt *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListInt_insert(LinkedListInt *list, int i, int value);

/**
 * Remove the i-th element of the list
 */
void LinkedListInt_remove(LinkedListInt *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Get the first occurrence of a value from the list
 *
 * @return the index of value or -1 if not found
 */
int LinkedListInt_findIndex(LinkedListInt list, int value);

/**
 * Get the last occurrence of a value from the list
 *
 * @return the index of value or -1 if not found
 */
int LinkedListInt_findIndexLast(LinkedListInt list, int value);

#endif