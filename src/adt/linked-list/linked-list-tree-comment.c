#include "adt/linked-list/linked-list-tree-comment.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListTreeComment LinkedListTreeComment_create()
{
    LinkedListTreeComment list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListTreeComment_free(LinkedListTreeComment *list)
{
    LinkedListTreeCommentNode *node = list->front;
    while (node != NULL) {
        LinkedListTreeCommentNode *temp = node;
        node = node->next;
        TreeComment_freeChildren(&temp->value);
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListTreeComment_isEmpty(LinkedListTreeComment list)
{
    return list.length == 0;
}

TreeComment LinkedListTreeComment_front(LinkedListTreeComment list)
{
    return list.front->value;
}

TreeComment LinkedListTreeComment_back(LinkedListTreeComment list)
{
    return list.back->value;
}

int LinkedListTreeComment_length(LinkedListTreeComment list)
{
    return list.length;
}

TreeComment LinkedListTreeComment_getElement(LinkedListTreeComment list, int i)
{
    static TreeComment none; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListTreeCommentNode *node;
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

TreeComment *LinkedListTreeComment_getElementPointer(LinkedListTreeComment list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListTreeCommentNode *node;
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

void LinkedListTreeComment_setElement(LinkedListTreeComment list, int i, TreeComment value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListTreeCommentNode *node;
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

void LinkedListTreeComment_pushFront(LinkedListTreeComment *list, TreeComment value)
{
    LinkedListTreeCommentNode *newNode = malloc(sizeof(LinkedListTreeCommentNode));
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

void LinkedListTreeComment_popFront(LinkedListTreeComment *list)
{
    if (list->length == 0) return;

    LinkedListTreeCommentNode *frontNode = list->front;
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

void LinkedListTreeComment_pushBack(LinkedListTreeComment *list, TreeComment value)
{
    LinkedListTreeCommentNode *newNode = malloc(sizeof(LinkedListTreeCommentNode));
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

void LinkedListTreeComment_popBack(LinkedListTreeComment *list)
{
    if (list->length == 0) return;

    LinkedListTreeCommentNode *backNode = list->back;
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

void LinkedListTreeComment_insert(LinkedListTreeComment *list, int i, TreeComment value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListTreeComment_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListTreeComment_pushBack(list, value);
    }
    else {
        LinkedListTreeCommentNode *newNode = malloc(sizeof(LinkedListTreeCommentNode));
        newNode->value = value;

        LinkedListTreeCommentNode *node;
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

void LinkedListTreeComment_remove(LinkedListTreeComment *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListTreeComment_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListTreeComment_popBack(list);
    }
    else {
        LinkedListTreeCommentNode *node;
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

int LinkedListTreeComment_findIndexById(LinkedListTreeComment list, int id)
{
    LinkedListTreeCommentNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && node->value.comment.comment_id != id) {
        node = node->next;
        i++;
    }

    if (node != NULL && node->value.comment.comment_id == id) {
        return i;
    }
    else {
        return -1;
    }
}

TreeComment *LinkedListTreeComment_findTreeById(LinkedListTreeComment list, int id)
{
    LinkedListTreeCommentNode *node = list.front;
    TreeComment *tree = NULL;
    int i = 0;
    while (i < list.length && node != NULL && tree == NULL) {
        tree = TreeComment_findTreeById(&node->value, id);
        node = node->next;
        i++;
    }

    return tree;
}