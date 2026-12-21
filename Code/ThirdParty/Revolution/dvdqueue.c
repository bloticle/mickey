#define NULL ((void*)0)

typedef unsigned long u32;
typedef long s32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef struct DVDCommandBlock {
    struct DVDCommandBlock* next;
    struct DVDCommandBlock* prev;
} DVDCommandBlock;

typedef struct {
    DVDCommandBlock* next;
    DVDCommandBlock* prev;
} DVDQueue;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

#define MAX_QUEUES 4

static DVDQueue WaitingQueue[MAX_QUEUES];

void __DVDClearWaitingQueue(void) {
    u32 i;
    for (i = 0; i < MAX_QUEUES; i++) {
        DVDCommandBlock* q = (DVDCommandBlock*)&WaitingQueue[i];
        q->next = q;
        q->prev = q;
    }
}

BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock* block) {
    BOOL enabled = OSDisableInterrupts();
    DVDQueue* q = &WaitingQueue[prio];
    q->prev->next = block;
    block->prev = q->prev;
    block->next = (DVDCommandBlock*)q;
    q->prev = block;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

static DVDCommandBlock* PopWaitingQueuePrio(s32 prio) {
    DVDCommandBlock* tmp;
    BOOL enabled;
    DVDQueue* q;

    enabled = OSDisableInterrupts();
    q = &WaitingQueue[prio];
    tmp = q->next;
    q->next = tmp->next;
    tmp->next->prev = (DVDCommandBlock*)q;
    OSRestoreInterrupts(enabled);

    tmp->next = NULL;
    tmp->prev = NULL;
    return tmp;
}

DVDCommandBlock* __DVDPopWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDQueue* q;

    enabled = OSDisableInterrupts();
    for (i = 0; i < MAX_QUEUES; i++) {
        q = &WaitingQueue[i];
        if (q->next != (DVDCommandBlock*)q) {
            OSRestoreInterrupts(enabled);
            return PopWaitingQueuePrio((s32)i);
        }
    }
    OSRestoreInterrupts(enabled);
    return NULL;
}

BOOL __DVDCheckWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDQueue* q;

    enabled = OSDisableInterrupts();
    for (i = 0; i < MAX_QUEUES; i++) {
        q = &WaitingQueue[i];
        if (q->next != (DVDCommandBlock*)q) {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }
    OSRestoreInterrupts(enabled);
    return FALSE;
}

DVDCommandBlock* __DVDGetNextWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDQueue* q;
    DVDCommandBlock* tmp;

    enabled = OSDisableInterrupts();
    for (i = 0; i < MAX_QUEUES; i++) {
        q = &WaitingQueue[i];
        tmp = q->next;
        if (tmp != (DVDCommandBlock*)q) {
            OSRestoreInterrupts(enabled);
            return tmp;
        }
    }
    OSRestoreInterrupts(enabled);
    return NULL;
}

BOOL __DVDDequeueWaitingQueue(DVDCommandBlock* block) {
    BOOL enabled;
    DVDCommandBlock* prev;
    DVDCommandBlock* next;

    enabled = OSDisableInterrupts();
    prev = block->prev;
    next = block->next;
    if (prev == NULL || next == NULL) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    prev->next = next;
    next->prev = prev;
    OSRestoreInterrupts(enabled);
    return TRUE;
}
