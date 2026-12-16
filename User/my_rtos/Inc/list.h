#pragma once

#include "config.h"
#include <stddef.h> // introducting offsetof

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

typedef uint32_t tick_t;

Class (ListNode_t) {
    ListNode_t *next;
    ListNode_t *prev;
    tick_t value;
    void *theList;
};

Class (List_t) {
    uint32_t count;  
    ListNode_t head;
    ListNode_t *saveNode;   //当前调度的节点
};

static inline ListNode_t *ListGetFirst(List_t *list) {
    if (list->count == 0) return NULL;
    return list->head.next;
}

static inline ListNode_t *ListGetLast(List_t *list) {
    if (list->count == 0) return NULL;
    return list->head.prev;
}

static inline uint8_t ListIsEmpty(const List_t *list) {
    return list->count == 0 && list->head.next == &list->head;
}

uint8_t ListInit(List_t *list);
uint8_t ListNodeInit(ListNode_t *node);

// 逻辑尾插，插入 saveNode 之前
uint8_t ListAddEnd(List_t *list, ListNode_t *node);
// 有序插入，反向查找
uint8_t ListAdd(List_t *list, ListNode_t *node);
uint8_t ListRemove(List_t *list, ListNode_t *node);