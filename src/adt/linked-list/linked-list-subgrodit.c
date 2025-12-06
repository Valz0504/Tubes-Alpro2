#include "adt/linked-list/linked-list-subgrodit.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListSubgroddit LinkedListSubgrodit_create()
{
    LinkedListSubgroddit list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListSubgrodit_free(LinkedListSubgroddit *list)
{
    LinkedListSubgrodditNode *node = list->front;
    while (node != NULL) {
        LinkedListSubgrodditNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListSubgrodit_isEmpty(LinkedListSubgroddit list)
{
    return list.length == 0;
}

Subgrodit LinkedListSubgrodit_front(LinkedListSubgroddit list)
{
    return list.front->value;
}

Subgrodit LinkedListSubgrodit_back(LinkedListSubgroddit list)
{
    return list.back->value;
}

int LinkedListSubgrodit_length(LinkedListSubgroddit list)
{
    return list.length;
}

Subgrodit LinkedListSubgrodit_getElement(LinkedListSubgroddit list, int i)
{
    static Subgrodit none; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListSubgrodditNode *node;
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

Subgrodit *LinkedListSubgrodit_getElementPointer(LinkedListSubgroddit list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListSubgrodditNode *node;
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

void LinkedListSubgrodit_setElement(LinkedListSubgroddit list, int i, Subgrodit value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListSubgrodditNode *node;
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

void LinkedListSubgrodit_pushFront(LinkedListSubgroddit *list, Subgrodit value)
{
    LinkedListSubgrodditNode *newNode = malloc(sizeof(LinkedListSubgrodditNode));
    newNode->value = value;
    newNode->next = list->front;
    newNode->prev = NULL;

    if (list->front == NULL) {
        // List masih kosong
        list->back = newNode;
    }
    else {
        // List sudah ada isi
        list->front->prev = newNode;
    }
    list->front = newNode;
    list->length++;
}

void LinkedListSubgrodit_popFront(LinkedListSubgroddit *list)
{
    if (list->length == 0) return;

    LinkedListSubgrodditNode *frontNode = list->front;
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

void LinkedListSubgrodit_pushBack(LinkedListSubgroddit *list, Subgrodit value)
{
    LinkedListSubgrodditNode *newNode = malloc(sizeof(LinkedListSubgrodditNode));
    newNode->value = value;
    newNode->prev = list->back;
    newNode->next = NULL;

    if (list->back == NULL) {
        // List masih kosong
        list->front = newNode;
    }
    else {
        // List sudah ada isi
        list->back->next = newNode;
    }
    list->back = newNode;
    list->length++;
}

void LinkedListSubgrodit_popBack(LinkedListSubgroddit *list)
{
    if (list->length == 0) return;

    LinkedListSubgrodditNode *backNode = list->back;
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

void LinkedListSubgrodit_insert(LinkedListSubgroddit *list, int i, Subgrodit value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListSubgrodit_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListSubgrodit_pushBack(list, value);
    }
    else {
        LinkedListSubgrodditNode *newNode = malloc(sizeof(LinkedListSubgrodditNode));
        newNode->value = value;

        LinkedListSubgrodditNode *node;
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
            list->length++;
            if (node->next != NULL) {
                newNode->next = node->next;
                node->next->prev = newNode;
            }
            node->next = newNode;
            newNode->prev = node;
        }
    }
}

void LinkedListSubgrodit_remove(LinkedListSubgroddit *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListSubgrodit_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListSubgrodit_popBack(list);
    }
    else {
        LinkedListSubgrodditNode *node;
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
            list->length--;
            node->prev->next = node->next;
            node->next->prev = node->prev;
            free(node);
        }
    }
}

int LinkedListSubgrodit_findIndexById(LinkedListSubgroddit list, const char *id)
{
    LinkedListSubgrodditNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.subgrodit_id, id) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.subgrodit_id, id) == 0) {
        return i;
    }
    else {
        return -1;
    }
}

Subgrodit *LinkedListSubgrodit_findPointerById(LinkedListSubgroddit list, const char *id)
{
    LinkedListSubgrodditNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.subgrodit_id, id) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.subgrodit_id, id) == 0) {
        return &node->value;
    }
    else {
        return NULL;
    }
}