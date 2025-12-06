#include "adt/linked-list/linked-list-int.h"
#include <stdio.h>
#include <stdlib.h>

LinkedListInt LinkedListInt_create()
{
    LinkedListInt list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListInt_free(LinkedListInt *list)
{
    LinkedListIntNode *node = list->front;
    while (node != NULL) {
        LinkedListIntNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListInt_isEmpty(LinkedListInt list)
{
    return list.length == 0;
}

int LinkedListInt_front(LinkedListInt list)
{
    return list.front->value;
}

int LinkedListInt_back(LinkedListInt list)
{
    return list.back->value;
}

int LinkedListInt_length(LinkedListInt list)
{
    return list.length;
}

int LinkedListInt_getElement(LinkedListInt list, int i)
{
    if (i < 0 || i >= list.length) return 0;

    LinkedListIntNode *node;
    if (i < list.length / 2) { // Optimasi ga jelas hehe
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
    if (node == NULL) return 0;
    else return node->value;
}

int *LinkedListInt_getElementPointer(LinkedListInt list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListIntNode *node;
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

void LinkedListInt_setElement(LinkedListInt list, int i, int value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListIntNode *node;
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

void LinkedListInt_pushFront(LinkedListInt *list, int value)
{
    LinkedListIntNode *newNode = malloc(sizeof(LinkedListIntNode));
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

void LinkedListInt_popFront(LinkedListInt *list)
{
    if (list->length == 0) return;

    LinkedListIntNode *frontNode = list->front;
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

void LinkedListInt_pushBack(LinkedListInt *list, int value)
{
    LinkedListIntNode *newNode = malloc(sizeof(LinkedListIntNode));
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

void LinkedListInt_popBack(LinkedListInt *list)
{
    if (list->length == 0) return;

    LinkedListIntNode *backNode = list->back;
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

void LinkedListInt_insert(LinkedListInt *list, int i, int value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListInt_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListInt_pushBack(list, value);
    }
    else {
        LinkedListIntNode *newNode = malloc(sizeof(LinkedListIntNode));
        newNode->value = value;

        LinkedListIntNode *node;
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

void LinkedListInt_remove(LinkedListInt *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListInt_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListInt_popBack(list);
    }
    else {
        LinkedListIntNode *node;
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

int LinkedListInt_findIndex(LinkedListInt list, int value)
{
    LinkedListIntNode *node = list.front;
    int i = list.length - 1;
    while (i >= 0 && node != NULL && node->value != value) {
        node = node->prev;
        i--;
    }
    if (node != NULL && node->value == value) {
        return i;
    }
    else {
        return -1;
    }
}

int LinkedListInt_findIndexLast(LinkedListInt list, int value)
{
    {
        LinkedListIntNode *node = list.front;
        int i = 0;
        while (i < list.length && node != NULL && node->value != value) {
            node = node->next;
            i++;
        }
        if (node != NULL && node->value == value) {
            return i;
        }
        else {
            return -1;
        }
    }
}