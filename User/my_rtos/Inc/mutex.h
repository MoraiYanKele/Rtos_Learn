#pragma once 

#include "config.h"
#include "schedule.h"

Class (Mutex_t) {
    uint8_t lockCount; // 递归计数
    uint32_t blockTable; // 阻塞任务表 
    TaskHandle_t ownerTask;  // 持锁任务句柄
};

Mutex_t *MutexCreate(void);
uint8_t MutexDelete(Mutex_t *mutex);
uint8_t MutexLock(Mutex_t *mutex, uint32_t ticks);
uint8_t MutexUnlock(Mutex_t *mutex);