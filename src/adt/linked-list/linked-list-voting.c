#include "adt/linked-list/linked-list-voting.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListVoting LinkedListVoting_create()
{
    LinkedListVoting list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListVoting_free(LinkedListVoting *list)
{
    LinkedListVotingNode *node = list->front;
    while (node != NULL) {
        LinkedListVotingNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListVoting_isEmpty(LinkedListVoting list)
{
    return list.length == 0;
}

Voting LinkedListVoting_front(LinkedListVoting list)
{
    return list.front->value;
}

Voting LinkedListVoting_back(LinkedListVoting list)
{
    return list.back->value;
}

int LinkedListVoting_length(LinkedListVoting list)
{
    return list.length;
}

Voting LinkedListVoting_getElement(LinkedListVoting list, int i)
{
    static Voting none; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListVotingNode *node;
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

Voting *LinkedListVoting_getElementPointer(LinkedListVoting list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListVotingNode *node;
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

void LinkedListVoting_setElement(LinkedListVoting list, int i, Voting value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListVotingNode *node;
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

void LinkedListVoting_pushFront(LinkedListVoting *list, Voting value)
{
    LinkedListVotingNode *newNode = malloc(sizeof(LinkedListVotingNode));
    newNode->value = value;
    newNode->next = list->front;
    newNode->prev = NULL;
    list->front->prev = newNode;
    list->front = newNode;
    list->length++;
}

void LinkedListVoting_popFront(LinkedListVoting *list)
{
    if (list->length == 0) return;

    LinkedListVotingNode *frontNode = list->front;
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

void LinkedListVoting_pushBack(LinkedListVoting *list, Voting value)
{
    LinkedListVotingNode *newNode = malloc(sizeof(LinkedListVotingNode));
    newNode->value = value;
    newNode->prev = list->back;
    newNode->next = NULL;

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

void LinkedListVoting_popBack(LinkedListVoting *list)
{
    if (list->length == 0) return;

    LinkedListVotingNode *backNode = list->back;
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

void LinkedListVoting_insert(LinkedListVoting *list, int i, Voting value)
{
    if (i < 0 || i > list->length) return;

    if (i == 0) {
        LinkedListVoting_pushFront(list, value);
    }
    else if (i == list->length) {
        LinkedListVoting_pushBack(list, value);
    }
    else {
        LinkedListVotingNode *newNode = malloc(sizeof(LinkedListVotingNode));
        newNode->value = value;

        LinkedListVotingNode *node;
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

void LinkedListVoting_remove(LinkedListVoting *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListVoting_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListVoting_popBack(list);
    }
    else {
        LinkedListVotingNode *node;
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
    list->length--;
}

int LinkedListVoting_findPostTarget(LinkedListVoting list, int user_id_int, const char* targetType, const char *post_id)
{
    char uid[20];
    changeIntegerUserToString(user_id_int, uid);   // "USER002"

    LinkedListVotingNode *curr = list.front;
    for (int i = 0; i < list.length; i++) {

        // cocokkan jenis target
        if (strcmp(curr->value.target_type, "POST") == 0) {

            // cocokkan user_id STRING
            if (strcmp(curr->value.user_id, uid) == 0 && 
                strcmp(curr->value.target_id.post_id, post_id) == 0)
            {
                return i;
            }
        }

        curr = curr->next;
    }

    return -1;
}

int LinkedListVoting_findCommentTarget(LinkedListVoting list, int user_id_int, const char* targetType, int comment_id)
{
    char uid[20];
    changeIntegerUserToString(user_id_int, uid);

    LinkedListVotingNode *curr = list.front;
    for (int i = 0; i < list.length; i++) {

        if (strCompare(curr->value.target_type, "COMMENT") == 0) {

            if (strCompare(curr->value.user_id, uid) == 0 &&
                curr->value.target_id.comment_id == comment_id)
            {
                return i;
            }
        }

        curr = curr->next;
    }

    return -1;
}

void LinkedListVoting_update(LinkedListVoting *list, int i, const char *new_vote_type)
{
    if (i < 0 || i >= list->length) return;

    LinkedListVotingNode *curr = list->front;

    for (int j = 0; j < i; j++)
        curr = curr->next;

    strNCopy(curr->value.vote_type, new_vote_type, MAX_LENGTH);
}