#include "adt/linked-list/linked-list-post.h"
#include "utils/string/string.h"
#include <stdlib.h>

LinkedListPost LinkedListPost_create()
{
    LinkedListPost list = {
        .length = 0,
        .front = NULL,
        .back = NULL};

    return list;
}

void LinkedListPost_free(LinkedListPost *list)
{
    LinkedListPostNode *node = list->front;
    while (node != NULL) {
        LinkedListPostNode *temp = node;
        node = node->next;
        free(temp);
    }
    list->front = NULL;
    list->back = NULL;
    list->length = 0;
}

boolean LinkedListPost_isEmpty(LinkedListPost list)
{
    return list.length == 0;
}

Post LinkedListPost_front(LinkedListPost list)
{
    return list.front->value;
}

Post LinkedListPost_back(LinkedListPost list)
{
    return list.back->value;
}

int LinkedListPost_length(LinkedListPost list)
{
    return list.length;
}

Post LinkedListPost_getElement(LinkedListPost list, int i)
{
    static Post none; // return value of nothing
    if (i < 0 || i >= list.length) return none;

    LinkedListPostNode *node;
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

Post *LinkedListPost_getElementPointer(LinkedListPost list, int i)
{
    if (i < 0 || i >= list.length) return NULL;

    LinkedListPostNode *node;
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

void LinkedListPost_setElement(LinkedListPost list, int i, Post value)
{
    if (i < 0 || i >= list.length) return;

    LinkedListPostNode *node;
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

void LinkedListPost_pushFront(LinkedListPost *list, Post value)
{
    LinkedListPostNode *newNode = malloc(sizeof(LinkedListPostNode));
    newNode->value = value;
    newNode->next = list->front;
    newNode->prev = NULL;

    if (list->front != NULL) {
        list->front->prev = newNode;
    }
    else {
        // Jika list kosong, node baru juga menjadi elemen belakang
        list->back = newNode;
    }

    list->front = newNode;
    list->length++;
}

void LinkedListPost_popFront(LinkedListPost *list)
{
    if (list->length == 0) return;

    LinkedListPostNode *frontNode = list->front;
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

void LinkedListPost_pushBack(LinkedListPost *list, Post value)
{
    LinkedListPostNode *newNode = malloc(sizeof(LinkedListPostNode));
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

void LinkedListPost_popBack(LinkedListPost *list)
{
    if (list->length == 0) return;

    LinkedListPostNode *backNode = list->back;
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

void LinkedListPost_insert(LinkedListPost *list, int i, Post value)
{
    /* 1. Validasi Indeks */
    if (i < 0 || i > list->length) return;

    /* 2. Insert di Depan */
    if (i == 0) {
        LinkedListPost_pushFront(list, value);
    }
    /* 3. Insert di Belakang */
    else if (i == list->length) {
        LinkedListPost_pushBack(list, value);
    }
    /* 4. Insert di Tengah (Logic Baru) */
    else {
        LinkedListPostNode *newNode = malloc(sizeof(LinkedListPostNode));
        if (newNode == NULL) return; // Safety check malloc

        newNode->value = value;
        newNode->next = NULL; // Wajib inisialisasi
        newNode->prev = NULL; // Wajib inisialisasi

        // Cari node yang saat ini menempati indeks 'i' (sebut saja curr)
        // Kita akan menyisipkan newNode SEBELUM curr.
        LinkedListPostNode *curr;

        if (i < list->length / 2) {
            curr = list->front;
            for (int k = 0; k < i; k++) {
                curr = curr->next;
            }
        }
        else {
            curr = list->back;
            for (int k = list->length - 1; k > i; k--) {
                curr = curr->prev;
            }
        }

        // Proses Linking: [prevNode] <-> [newNode] <-> [curr]
        if (curr != NULL) {
            LinkedListPostNode *prevNode = curr->prev;

            // Hubungkan newNode dengan curr
            newNode->next = curr;
            curr->prev = newNode;

            // Hubungkan newNode dengan prevNode
            newNode->prev = prevNode;
            if (prevNode != NULL) {
                prevNode->next = newNode;
            }
            else {
                list->front = newNode; // Seharusnya tidak terjadi karena i!=0, tapi aman
            }
        }

        // Update Length (PENTING!)
        list->length++;
    }
}

void LinkedListPost_remove(LinkedListPost *list, int i)
{
    if (i < 0 || i >= list->length) return;

    if (i == 0) {
        LinkedListPost_popFront(list);
    }
    else if (i == list->length - 1) {
        LinkedListPost_popBack(list);
    }
    else {
        LinkedListPostNode *node;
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

int LinkedListPost_findIndexById(LinkedListPost list, const char *id)
{
    LinkedListPostNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.post_id, id) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.post_id, id) == 0) {
        return i;
    }
    else {
        return -1;
    }
}

Post *LinkedListPost_findPointerById(LinkedListPost list, const char *id)
{
    LinkedListPostNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.post_id, id) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.post_id, id) == 0) {
        return &node->value;
    }
    else {
        return NULL;
    }
}

Post *LinkedListPost_findPointerByTitle(LinkedListPost list, const char *title)
{
    LinkedListPostNode *node = list.front;
    int i = 0;
    while (i < list.length && node != NULL && strCompare(node->value.title, title) != 0) {
        node = node->next;
        i++;
    }
    if (node != NULL && strCompare(node->value.title, title) == 0) {
        return &node->value;
    }
    else {
        return NULL;
    }
}
