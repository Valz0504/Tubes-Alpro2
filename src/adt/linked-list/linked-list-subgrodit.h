#ifndef LINKEDLISTSUBGRODIT_H
#define LINKEDLISTSUBGRODIT_H

#include "adt/boolean.h"
#include "core/subgrodit/subgrodit.h"
#include <stdlib.h>

typedef struct LinkedListSubgrodditNode {
    Subgrodit value;
    struct LinkedListSubgrodditNode *next;
    struct LinkedListSubgrodditNode *prev;
} LinkedListSubgrodditNode;

typedef struct LinkedListSubgroddit {
    int length;
    LinkedListSubgrodditNode *front;
    LinkedListSubgrodditNode *back;
} LinkedListSubgroddit;

/***************** CONSTRUCTOR *****************/

/**
 * Return an empty list.
 *
 * @return empty list
 */
LinkedListSubgroddit LinkedListSubgrodit_create();

/**
 * Emptying the list. Deallocating every node.
 */
void LinkedListSubgrodit_free(LinkedListSubgroddit *list);

/***************** PREDICATE *****************/

/**
 * Check if list is empty.
 *
 * @return list.length == 0
 */
boolean LinkedListSubgrodit_isEmpty(LinkedListSubgroddit list);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of front of list
 *
 * @return the value of list.front
 */
Subgrodit LinkedListSubgrodit_front(LinkedListSubgroddit list);

/**
 * Return the value of back of list
 *
 * @return the value of list.back
 */
Subgrodit LinkedListSubgrodit_back(LinkedListSubgroddit list);

/**
 * Return the length of list
 *
 * @return list.length
 */
int LinkedListSubgrodit_length(LinkedListSubgroddit list);

/**
 * Get the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the value of i-th element or 0 if i is out of bound
 */
Subgrodit LinkedListSubgrodit_getElement(LinkedListSubgroddit list, int i);

/**
 * Get the pointer to the value of i-th element from the list.
 * Returns 0 if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 * @return the pointer to the value of i-th element or NULL if i is out of bound
 */
Subgrodit *LinkedListSubgrodit_getElementPointer(LinkedListSubgroddit list, int i);

/**
 * Change the value of i-th element from the list.
 * Do nothing if i is out of bound (i < 0 or i >= list.length).
 *
 * @param list linked list int
 * @param i index
 */
void LinkedListSubgrodit_setElement(LinkedListSubgroddit list, int i, Subgrodit value);

/***************** BASIC OPERATION *****************/

/**
 * Add an element as first element of the list
 */
void LinkedListSubgrodit_pushFront(LinkedListSubgroddit *list, Subgrodit value);

/**
 * Remove the first element of the list
 */
void LinkedListSubgrodit_popFront(LinkedListSubgroddit *list);

/**
 * Add an element as last element of the list
 */
void LinkedListSubgrodit_pushBack(LinkedListSubgroddit *list, Subgrodit value);

/**
 * Remove the last element of the list
 */
void LinkedListSubgrodit_popBack(LinkedListSubgroddit *list);

/**
 * Add an element as the i-th element of the list
 */
void LinkedListSubgrodit_insert(LinkedListSubgroddit *list, int i, Subgrodit value);

/**
 * Remove the i-th element of the list
 */
void LinkedListSubgrodit_remove(LinkedListSubgroddit *list, int i);

/***************** OTHER OPERATION *****************/

/**
 * Get the index of first occurrence of an id from the list
 *
 * @return the index of the id or -1 if not found
 */
int LinkedListSubgrodit_findIndexById(LinkedListSubgroddit list, const char *id);

/**
 * Get the pointer to subgrodit with the id from the list
 *
 * @return the pointer to subgrodit with the id or NULL if not found
 */
Subgrodit *LinkedListSubgrodit_findPointerById(LinkedListSubgroddit list, const char *id);

#endif
