#include "adt/linked-list/linked-list-user.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListUser LinkedListUser_create()
{
    LinkedListUser list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListUser_free(LinkedListUser *list)
{
    LinkedListUserNode *node = list->front;
    while (node != NULL) {
        LinkedListUserNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListUser_isEmpty(LinkedListUser list)
{
    return list.length == 0;
}

User LinkedListUser_front(LinkedListUser list)
{
    return list.front->value;
}

User LinkedListUser_back(LinkedListUser list)
{
    return list.back->value;
}

int LinkedListUser_length(LinkedListUser list)
{
    return list.length;
}

User LinkedListUser_getElement(LinkedListUser list, int i)
{
    static User none; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListUserNode *node;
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

User *LinkedListUser_getElementPointer(LinkedListUser list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListUserNode *node;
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

void LinkedListUser_setElement(LinkedListUser list, int i, User value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListUserNode *node;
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

void LinkedListUser_pushFront(LinkedListUser *list, User value)
{
    LinkedListUserNode *newNode = malloc(sizeof(LinkedListUserNode));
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

void LinkedListUser_popFront(LinkedListUser *list)
{
    if (list->length == 0) return;

    LinkedListUserNode *frontNode = list->front;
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

void LinkedListUser_pushBack(LinkedListUser *list, User value)
{
    LinkedListUserNode *newNode = malloc(sizeof(LinkedListUserNode));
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

void LinkedListUser_popBack(LinkedListUser *list)
{
    if (list->length == 0) return;

    LinkedListUserNode *backNode = list->back;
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

void LinkedListUser_insert(LinkedListUser *list, int i, User value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListUser_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListUser_pushBack(list, value);
    }
    else {
        LinkedListUserNode *newNode = malloc(sizeof(LinkedListUserNode));
        newNode->value = value;

        LinkedListUserNode *node;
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

void LinkedListUser_remove(LinkedListUser *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListUser_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListUser_popBack(list);
    }
    else {
        LinkedListUserNode *node;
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

int LinkedListUser_findIndexById(LinkedListUser list, const char *id)
{
    LinkedListUserNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.user_id, id) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.user_id, id) == 0) {
        return i;
    }
    else {
        return -1;
    }
}

User *LinkedListUser_findPointerById(LinkedListUser list, const char *id)
{
    LinkedListUserNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.user_id, id) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.user_id, id) == 0) {
        return &node->value;
    }
    else {
        return NULL;
    }
}

int LinkedListUser_findIndexByUsername(LinkedListUser list, const char *username)
{
    LinkedListUserNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.username, username) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.username, username) == 0) {
        return i;
    }
    else {
        return -1;
    }
}

User *LinkedListUser_findPointerByUsername(LinkedListUser list, const char *username)
{
    LinkedListUserNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.username, username) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.username, username) == 0) {
        return &node->value;
    }
    else {
        return NULL;
    }
}