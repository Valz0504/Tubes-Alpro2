    #include "adt/linked-list/linked-list-str.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListStr LinkedListStr_create()
{
    LinkedListStr list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListStr_free(LinkedListStr *list)
{
    LinkedListStrNode *node = list->front;
    while (node != NULL) {
        LinkedListStrNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListStr_isEmpty(LinkedListStr list)
{
    return list.length == 0;
}

char *LinkedListStr_front(LinkedListStr list)
{
    return list.front->value;
}

char *LinkedListStr_back(LinkedListStr list)
{
    return list.back->value;
}

int LinkedListStr_length(LinkedListStr list)
{
    return list.length;
}

char *LinkedListStr_getElement(LinkedListStr list, int i)
{
    static char none[] = {'\0'}; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListStrNode *node;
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

void LinkedListStr_setElement(LinkedListStr list, int i, const char *value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListStrNode *node;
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
        int n = strLength(value);
        int i = 0;
        while (i < n && i < MAX_LENGTH) {
            node->value[i] = value[i];
            i++;
        }
        node->value[i] = '\0';
    }
}

void LinkedListStr_pushFront(LinkedListStr *list, const char *value)
{
    LinkedListStrNode *newNode = malloc(sizeof(LinkedListStrNode));
    int n = strLength(value);
    int i = 0;
    while (i < n && i < MAX_LENGTH) {
        newNode->value[i] = value[i];
        i++;
    }
    newNode->value[i] = '\0';
    newNode->next = list->front;
    newNode->prev = NULL;
    list->front->prev = newNode;
    list->front = newNode;
    list->length++;
}

void LinkedListStr_popFront(LinkedListStr *list)
{
    if (list->length == 0) return;

    LinkedListStrNode *frontNode = list->front;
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

void LinkedListStr_pushBack(LinkedListStr *list, const char *value)
{
    LinkedListStrNode *newNode = malloc(sizeof(LinkedListStrNode));
    int n = strLength(value);
    int i = 0;
    while (i < n && i < MAX_LENGTH) {
        newNode->value[i] = value[i];
        i++;
    }
    newNode->value[i] = '\0';
    newNode->next = NULL;
    newNode->prev = list->back;

    if (list->back == NULL) {
        // List masih kosong
        list->front = newNode;
        list->back = newNode;
    }
    else {
        // List sudah ada isi
        list->back->next = newNode;
        list->back = newNode;
    }

    list->length++;
}

void LinkedListStr_popBack(LinkedListStr *list)
{
    if (list->length == 0) return;

    LinkedListStrNode *backNode = list->back;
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

void LinkedListStr_insert(LinkedListStr *list, int i, const char *value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListStr_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListStr_pushBack(list, value);
    }
    else {
        LinkedListStrNode *newNode = malloc(sizeof(LinkedListStrNode));
        int n = strLength(value);
        int i = 0;
        while (i < n && i < MAX_LENGTH) {
            newNode->value[i] = value[i];
            i++;
        }
        newNode->value[i] = '\0';

        LinkedListStrNode *node;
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

void LinkedListStr_remove(LinkedListStr *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListStr_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListStr_popBack(list);
    }
    else {
        LinkedListStrNode *node;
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

int LinkedListStr_findIndex(LinkedListStr list, const char *value)
{
    LinkedListStrNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value, value) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value, value) == 0) {
        return i;
    }
    else {
        return -1;
    }
}