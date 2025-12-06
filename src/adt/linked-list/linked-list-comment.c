#include "adt/linked-list/linked-list-comment.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListComment LinkedListComment_create()
{
    LinkedListComment list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListComment_free(LinkedListComment *list)
{
    LinkedListCommentNode *node = list->front;
    while (node != NULL) {
        LinkedListCommentNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListComment_isEmpty(LinkedListComment list)
{
    return list.length == 0;
}

Comment LinkedListComment_front(LinkedListComment list)
{
    return list.front->value;
}

Comment LinkedListComment_back(LinkedListComment list)
{
    return list.back->value;
}

int LinkedListComment_length(LinkedListComment list)
{
    return list.length;
}

Comment LinkedListComment_getElement(LinkedListComment list, int i)
{
    static Comment none; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListCommentNode *node;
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

Comment *LinkedListComment_getElementPointer(LinkedListComment list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListCommentNode *node;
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

void LinkedListComment_setElement(LinkedListComment list, int i, Comment value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListCommentNode *node;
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

void LinkedListComment_pushFront(LinkedListComment *list, Comment value)
{
    LinkedListCommentNode *newNode = malloc(sizeof(LinkedListCommentNode));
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

void LinkedListComment_popFront(LinkedListComment *list)
{
    if (list->length == 0) return;

    LinkedListCommentNode *frontNode = list->front;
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

void LinkedListComment_pushBack(LinkedListComment *list, Comment value)
{
    LinkedListCommentNode *newNode = malloc(sizeof(LinkedListCommentNode));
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

void LinkedListComment_popBack(LinkedListComment *list)
{
    if (list->length == 0) return;

    LinkedListCommentNode *backNode = list->back;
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

void LinkedListComment_insert(LinkedListComment *list, int i, Comment value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListComment_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListComment_pushBack(list, value);
    }
    else {
        LinkedListCommentNode *newNode = malloc(sizeof(LinkedListCommentNode));
        newNode->value = value;

        LinkedListCommentNode *node;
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

void LinkedListComment_remove(LinkedListComment *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListComment_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListComment_popBack(list);
    }
    else {
        LinkedListCommentNode *node;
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

int LinkedListComment_find(LinkedListComment list, int comment_id)
{
    LinkedListCommentNode *curr = list.front;

    for (int i = 0; i < list.length; i++) {
        if (curr->value.comment_id == comment_id) {
            return i;
        }
        curr = curr->next;
    }
    return -1;
}

Comment *LinkedListComment_findPointerById(LinkedListComment list, int comment_id)
{
    LinkedListCommentNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && node->value.comment_id != comment_id) {
        node = node->next;
        i++;
    }
    if (node != NULL && node->value.comment_id == comment_id) {
        return &node->value;
    }
    else {
        return NULL;
    }
}
