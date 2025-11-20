#include "adt/linked-list/linked-list-subgrodit.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListSubgrodit LinkedListSubgrodit_create()
{
    LinkedListSubgrodit list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListSubgrodit_free(LinkedListSubgrodit *list)
{
    LinkedListSubgroditNode *node = list->front;
    while (node != NULL) {
        LinkedListSubgroditNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListSubgrodit_isEmpty(LinkedListSubgrodit list)
{
    return list.length == 0;
}

Subgrodit LinkedListSubgrodit_front(LinkedListSubgrodit list)
{
    return list.front->value;
}

Subgrodit LinkedListSubgrodit_back(LinkedListSubgrodit list)
{
    return list.back->value;
}

int LinkedListSubgrodit_length(LinkedListSubgrodit list)
{
    return list.length;
}

Subgrodit LinkedListSubgrodit_getElement(LinkedListSubgrodit list, int i)
{
    static Subgrodit none; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListSubgroditNode *node;
    if (i < list.length / 2) {
        node = list.front;
        while (i > 0 && node != NULL) {
            node = node->next;
            i--;
        }
    }
    else {
        node = list.back;
        while (i < list.length - 1 && node != NULL) {
            node = node->prev;
            i++;
        }
    }
    if (node == NULL) return none;
    else return node->value;
}

Subgrodit *LinkedListSubgrodit_getElementPointer(LinkedListSubgrodit list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListSubgroditNode *node;
    if (i < list.length / 2) {
        node = list.front;
        while (i > 0 && node != NULL) {
            node = node->next;
            i--;
        }
    }
    else {
        node = list.back;
        while (i < list.length - 1 && node != NULL) {
            node = node->prev;
            i++;
        }
    }
    if (node == NULL) return NULL;
    else return &node->value;
}

void LinkedListSubgrodit_setElement(LinkedListSubgrodit list, int i, Subgrodit value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListSubgroditNode *node;
    if (i < list.length / 2) {
        node = list.front;
        while (i > 0 && node != NULL) {
            node = node->next;
            i--;
        }
    }
    else {
        node = list.back;
        while (i < list.length - 1 && node != NULL) {
            node = node->prev;
            i++;
        }
    }

    if (node != NULL) {
        node->value = value;
    }
}

void LinkedListSubgrodit_pushFront(LinkedListSubgrodit *list, Subgrodit value)
{
    LinkedListSubgroditNode *newNode = malloc(sizeof(LinkedListSubgroditNode));
    newNode->value = value;
    newNode->next = list->front;
    newNode->prev = NULL;
    list->front->prev = newNode;
    list->front = newNode;
    list->length++;
}

void LinkedListSubgrodit_popFront(LinkedListSubgrodit *list)
{
    if (list->length == 0) return;

    LinkedListSubgroditNode *frontNode = list->front;
    if (list->length == 1) {
        list->front = NULL;
        list->back = NULL;
    }
    else {
        list->front = list->front->next;
        list->front->prev = NULL;
    }
    free(frontNode);
    list->length--;
}

void LinkedListSubgrodit_pushBack(LinkedListSubgrodit *list, Subgrodit value)
{
    LinkedListSubgroditNode *newNode = malloc(sizeof(LinkedListSubgroditNode));
    newNode->value = value;
    newNode->prev = list->back;
    newNode->next = NULL;
    list->back->next = newNode;
    list->back = newNode;
    list->length++;
}

void LinkedListSubgrodit_popBack(LinkedListSubgrodit *list)
{
    if (list->length == 0) return;

    LinkedListSubgroditNode *backNode = list->back;
    if (list->length == 1) {
        list->front = NULL;
        list->back = NULL;
    }
    else {
        list->back = list->back->prev;
        list->back->next = NULL;
    }
    free(backNode);
    list->length--;
}

void LinkedListSubgrodit_insert(LinkedListSubgrodit *list, int i, Subgrodit value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListSubgrodit_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListSubgrodit_pushBack(list, value);
    }
    else {
        LinkedListSubgroditNode *newNode = malloc(sizeof(LinkedListSubgroditNode));
        newNode->value = value;

        LinkedListSubgroditNode *node;
        if (i < list->length / 2) {
            node = list->front;
            while (i > 0 && node != NULL) {
                node = node->next;
                i--;
            }
        }
        else {
            node = list->back;
            while (i < list->length - 1 && node != NULL) {
                node = node->prev;
                i++;
            }
        }

        if (node != NULL) {
            if (node->next != NULL) {
                newNode->next = node->next;
                node->next->prev = newNode;
            }
            node->next = newNode;
            newNode->prev = node;
        }
    }
}

void LinkedListSubgrodit_remove(LinkedListSubgrodit *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListSubgrodit_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListSubgrodit_popBack(list);
    }
    else {
        LinkedListSubgroditNode *node;
        if (i < list->length / 2) {
            node = list->front;
            while (i > 0 && node != NULL) {
                node = node->next;
                i--;
            }
        }
        else {
            node = list->back;
            while (i < list->length - 1 && node != NULL) {
                node = node->prev;
                i++;
            }
        }

        if (node != NULL) {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            free(node);
        }
    }
}

int LinkedListSubgrodit_findIndexById(LinkedListSubgrodit list, const char *id)
{
    LinkedListSubgroditNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.subgrodit_id, id) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.subgrodit_id, id) != 0) {
        return i;
    }
    else {
        return -1;
    }
}

Subgrodit *LinkedListSubgrodit_findPointerById(LinkedListSubgrodit list, const char *id)
{
    LinkedListSubgroditNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.subgrodit_id, id) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.subgrodit_id, id) != 0) {
        return &node->value;
    }
    else {
        return NULL;
    }
}