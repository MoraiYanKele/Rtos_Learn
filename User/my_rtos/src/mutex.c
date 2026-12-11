#include "mutex.h"

Mutex_t *MutexCreate(void) {
    Mutex_t *mutex = Heap_Malloc(sizeof(Mutex_t));
    if (mutex == NULL) return NULL;

    mutex->blockTable = 0;
    mutex->ownerTask = NULL;
    mutex->lockCount = 0;

    return mutex;
}

uint8_t MutexDelete(Mutex_t *mutex) {
    if (mutex == NULL) return false;

    uint32_t basepri = EnterCritical();
    if (mutex->blockTable != 0) {
        ExitCritical(basepri);
        return false;
    }
    ExitCritical(basepri);
    Heap_Free(mutex);
    return true;
}

uint8_t MutexLock(Mutex_t *mutex, uint32_t ticks) {
    if (mutex == NULL) return false;

    uint32_t basepri = EnterCritical();
    TaskHandle_t curr_task = GetCurrentTCB();
    uint32_t curr_prio = curr_task->priority;

    if (mutex->ownerTask == NULL) {
        mutex->ownerTask = curr_task;
        mutex->lockCount = 1;
        ExitCritical(basepri);
        return true;
    }
    if (mutex->ownerTask == curr_task) {
        mutex->lockCount += 1;
        ExitCritical(basepri);
        return true;
    }

    if (ticks == 0) {
        ExitCritical(basepri);
        return false;
    }
    
    curr_task->waitTable = &mutex->blockTable;
    curr_task->waitResult = WAIT_PENDING;

    StateAdd(curr_task, curr_task->waitTable);
    StateAdd(curr_task, &stateTable[BLOCK]);
    StateAdd(curr_task, &stateTable[DELAY]);
    wakeTicksTable[curr_prio] = tickBase + ticks;

    StateRemove(curr_task, &stateTable[READY]);

    

    SwitchTask();
    ExitCritical(basepri);

    basepri = EnterCritical();
    WaitResult_t res = curr_task->waitResult;
    curr_task->waitResult = WAIT_NONE;

    if (res == WAIT_TIMEOUT) {
        ExitCritical(basepri);
        return false;
    } else {
        ExitCritical(basepri);
        return true;
    }
}