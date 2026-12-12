#include "list.h"

uint8_t ListInit(List_t *list) {
    if (list == NULL) return false;
    list->count = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    list->head.theList = list;
    list->saveNode = &list->head;
    return true;
}

uint8_t ListNodeInit(ListNode_t *node) {
    if (node == NULL) return false;

    node->next = NULL;
    node->prev = NULL;
    node->theList = NULL;
    node->value = 0;

    return true;
}

uint8_t ListAdd(List_t *list, ListNode_t *node) {
    if (list == NULL || node == NULL) return false;
    if (node->theList != NULL) return false;

    ListNode_t *find = list->head.prev;

    while (find != &list->head && find->value > node->value) 
        find = find->prev;

    node->next = find->next;
    node->prev = find;

    find->next->prev = node;
    find->next = node;

    node->theList = list;
    list->count++;

    return true;
}

uint8_t ListAddEnd(List_t *list, ListNode_t *node) {
    if (list == NULL || node == NULL) return false;
    if (node->theList != NULL) return false;

    ListNode_t *saveNode = list->saveNode;

    node->prev = saveNode->prev;
    node->next = saveNode;

    saveNode->prev->next = node;
    saveNode->prev = node;

    node->theList = list;
    list->count += 1;
    
    return true;
}

uint8_t ListRemove(List_t *list, ListNode_t *node) {
    if (list == NULL || node == NULL) return false;
    if (node == &list->head) return false;
    if (node->theList != list) return false; 

    if (list->saveNode == node) {
        list->saveNode = node->prev;
    }

    node->next->prev = node->prev;
    node->prev->next = node->next;

    node->next = NULL;
    node->prev = NULL;
    node->theList = NULL;

    list->count--;

    return true;
}