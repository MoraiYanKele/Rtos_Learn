#pragma once

#include "config.h"

Class (ListNode_t) {
    ListNode_t *next;
    ListNode_t *prev;
    uint64_t value;
    
    void *theList;
};

Class (List_t) {
    uint32_t count;  
    ListNode_t head;
    ListNode_t *saveNode;   //当前调度的节点
};

uint8_t ListInit(List_t *list);
uint8_t ListNodeInit(ListNode_t *node);
uint8_t ListAddEnd(List_t *list, ListNode_t *node);
uint8_t ListAdd(List_t *list, ListNode_t *node);
uint8_t ListRemove(List_t *list, ListNode_t *node);