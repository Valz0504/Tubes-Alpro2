#include "adt/linked-list/linked-list-social.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListSocial LinkedListSocial_create()
{
    LinkedListSocial list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListSocial_free(LinkedListSocial *list)
{
    LinkedListSocialNode *node = list->front;
    while (node != NULL) {
        LinkedListSocialNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListSocial_isEmpty(LinkedListSocial list)
{
    return list.length == 0;
}

Social LinkedListSocial_front(LinkedListSocial list)
{
    return list.front->value;
}

Social LinkedListSocial_back(LinkedListSocial list)
{
    return list.back->value;
}

int LinkedListSocial_length(LinkedListSocial list)
{
    return list.length;
}

Social LinkedListSocial_getElement(LinkedListSocial list, int i)
{
    static Social none; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListSocialNode *node;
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

Social *LinkedListSocial_getElementPointer(LinkedListSocial list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListSocialNode *node;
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

void LinkedListSocial_setElement(LinkedListSocial list, int i, Social value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListSocialNode *node;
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

void LinkedListSocial_pushFront(LinkedListSocial *list, Social value)
{
    LinkedListSocialNode *newNode = malloc(sizeof(LinkedListSocialNode));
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

void LinkedListSocial_popFront(LinkedListSocial *list)
{
    if (list->length == 0) return;

    LinkedListSocialNode *frontNode = list->front;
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

void LinkedListSocial_pushBack(LinkedListSocial *list, Social value)
{
    LinkedListSocialNode *newNode = malloc(sizeof(LinkedListSocialNode));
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

void LinkedListSocial_popBack(LinkedListSocial *list)
{
    if (list->length == 0) return;

    LinkedListSocialNode *backNode = list->back;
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

void LinkedListSocial_insert(LinkedListSocial *list, int i, Social value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListSocial_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListSocial_pushBack(list, value);
    }
    else {
        LinkedListSocialNode *newNode = malloc(sizeof(LinkedListSocialNode));
        newNode->value = value;

        LinkedListSocialNode *node;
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

void LinkedListSocial_remove(LinkedListSocial *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListSocial_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListSocial_popBack(list);
    }
    else {
        LinkedListSocialNode *node;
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

int LinkedListSocial_findIndex(LinkedListSocial list, Social social)
{
    LinkedListSocialNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && !(strCompare(node->value.follower_id, social.follower_id) == 0 && strCompare(node->value.following_id, social.following_id) == 0)) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.follower_id, social.follower_id) == 0 && strCompare(node->value.following_id, social.following_id) == 0) {
        return i;
    }
    else {
        return -1;
    }
}