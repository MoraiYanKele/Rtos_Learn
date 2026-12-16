#pragma once
#include "config.h"
#include "list.h"

Class (Queue_t) {
    uint8_t *startPoint;
    uint8_t *endPoint;
    uint8_t *readPoint;
    uint8_t *writePoint;
    uint32_t messageNumber;
    List_t sendList;
    List_t receiveList;
    uint32_t sendTable;
    uint32_t receiveTable;
    uint32_t nodeSize;
    uint32_t nodeNumber;
};

Queue_t *QueueCrate(uint32_t queueLength, uint32_t queueSize);

uint8_t QueueDelete(Queue_t *queue);

void WriteToQueue(Queue_t *queue, void *buff, uint32_t curreentTcbPriority);

uint8_t QueueSend(Queue_t *queue, void *buff, uint32_t ticks);
uint8_t QueueReceive(Queue_t *queue, void *buff, uint32_t ticks);
