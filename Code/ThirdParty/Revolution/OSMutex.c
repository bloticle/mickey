typedef unsigned long u32;
typedef signed long s32;
typedef int BOOL;

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    OSThread* head;
    OSThread* tail;
} OSThreadQueue;

typedef struct OSMutexLink {
    OSMutex* next;
    OSMutex* prev;
} OSMutexLink;

typedef struct OSMutexQueue {
    OSMutex* head;
    OSMutex* tail;
} OSMutexQueue;

struct OSMutex {
    OSThreadQueue queue;
    OSThread* thread;
    s32 count;
    OSMutexLink link;
};

typedef struct OSCond {
    OSThreadQueue queue;
} OSCond;

struct OSThread {
    char pad_000[0x2D0];
    s32 priority;      // 0x2D0
    s32 base;          // 0x2D4
    char pad_2D8[0x18];
    OSMutex* mutex;    // 0x2F0
    OSMutexQueue queueMutex; // 0x2F4
};

extern void OSInitThreadQueue(OSThreadQueue* queue);
extern OSThread* OSGetCurrentThread(void);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSSleepThread(OSThreadQueue* queue);
extern void OSWakeupThread(OSThreadQueue* queue);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern s32 __OSGetEffectivePriority(OSThread* thread);
extern void __OSPromoteThread(OSThread* thread, s32 priority);

#define ENQUEUE_MUTEX(mutex, queue, link)   \
    do {                                    \
        OSMutex* __prev;                    \
        __prev = (queue)->tail;             \
        if (__prev == 0) {                  \
            (queue)->head = (mutex);        \
        } else {                            \
            __prev->link.next = (mutex);    \
        }                                   \
        (mutex)->link.prev = __prev;        \
        (mutex)->link.next = 0;             \
        (queue)->tail = (mutex);            \
    } while (0)

#define DEQUEUE_MUTEX(mutex, queue, link)   \
    do {                                    \
        OSMutex* __next;                    \
        OSMutex* __prev;                    \
        __next = (mutex)->link.next;        \
        __prev = (mutex)->link.prev;        \
        if (__next == 0) {                  \
            (queue)->tail = __prev;         \
        } else {                            \
            __next->link.prev = __prev;     \
        }                                   \
        if (__prev == 0) {                  \
            (queue)->head = __next;         \
        } else {                            \
            __prev->link.next = __next;     \
        }                                   \
    } while (0)

#define DEQUEUE_HEAD(mutex, queue, link)    \
    do {                                    \
        OSMutex* __next;                    \
        (mutex) = (queue)->head;            \
        __next = (mutex)->link.next;        \
        if (__next == 0) {                  \
            (queue)->tail = 0;              \
        } else {                            \
            __next->link.prev = 0;          \
        }                                   \
        (queue)->head = __next;             \
    } while (0)

void OSInitMutex(OSMutex* mutex) {
    OSInitThreadQueue(&mutex->queue);
    mutex->thread = 0;
    mutex->count = 0;
}

void OSLockMutex(OSMutex* mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = OSGetCurrentThread();

    while (1) {
        OSThread* ownerThread = mutex->thread;
        if (ownerThread == 0) {
            mutex->thread = currentThread;
            mutex->count++;
            ENQUEUE_MUTEX(mutex, &currentThread->queueMutex, link);
            break;
        } else if (ownerThread == currentThread) {
            mutex->count++;
            break;
        } else {
            currentThread->mutex = mutex;
            __OSPromoteThread(mutex->thread, currentThread->priority);
            OSSleepThread(&mutex->queue);
            currentThread->mutex = 0;
        }
    }

    OSRestoreInterrupts(enabled);
}

void OSUnlockMutex(OSMutex* mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = OSGetCurrentThread();

    if (mutex->thread == currentThread && --mutex->count == 0) {
        DEQUEUE_MUTEX(mutex, &currentThread->queueMutex, link);
        mutex->thread = 0;

        if (currentThread->priority < currentThread->base) {
            currentThread->priority = __OSGetEffectivePriority(currentThread);
        }

        OSWakeupThread(&mutex->queue);
    }

    OSRestoreInterrupts(enabled);
}

void __OSUnlockAllMutex(OSThread* thread) {
    OSMutex* mutex;

    while (thread->queueMutex.head != 0) {
        DEQUEUE_HEAD(mutex, &thread->queueMutex, link);
        mutex->count = 0;
        mutex->thread = 0;
        OSWakeupThread(&mutex->queue);
    }
}

BOOL OSTryLockMutex(OSMutex* mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = OSGetCurrentThread();
    BOOL locked;

    if (mutex->thread == 0) {
        mutex->thread = currentThread;
        mutex->count++;
        ENQUEUE_MUTEX(mutex, &currentThread->queueMutex, link);
        locked = 1;
    } else if (mutex->thread == currentThread) {
        mutex->count++;
        locked = 1;
    } else {
        locked = 0;
    }

    OSRestoreInterrupts(enabled);
    return locked;
}

void OSInitCond(OSCond* cond) {
    OSInitThreadQueue(&cond->queue);
}

void OSWaitCond(OSCond* cond, OSMutex* mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = OSGetCurrentThread();

    if (mutex->thread == currentThread) {
        s32 count = mutex->count;
        mutex->count = 0;
        DEQUEUE_MUTEX(mutex, &currentThread->queueMutex, link);
        mutex->thread = 0;

        if (currentThread->priority < currentThread->base) {
            currentThread->priority = __OSGetEffectivePriority(currentThread);
        }

        OSDisableScheduler();
        OSWakeupThread(&mutex->queue);
        OSEnableScheduler();

        OSSleepThread(&cond->queue);

        OSLockMutex(mutex);
        mutex->count = count;
    }

    OSRestoreInterrupts(enabled);
}

void OSSignalCond(OSCond* cond) {
    OSWakeupThread(&cond->queue);
}
