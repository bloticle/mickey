typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;
typedef double f64;
typedef int BOOL;
typedef s32 OSPriority;
typedef s64 OSTime;

#define TRUE 1
#define FALSE 0

#define OS_PRIORITY_MIN 0
#define OS_PRIORITY_MAX 31
#define OS_THREAD_STACK_MAGIC 0xDEADBABE

#define OS_THREAD_STATE_EXITED  0
#define OS_THREAD_STATE_READY   1
#define OS_THREAD_STATE_RUNNING 2
#define OS_THREAD_STATE_WAITING 4
#define OS_THREAD_STATE_MORIBUND 8

#define OS_THREAD_ATTR_DETACH 0x0001u

#define OS_CONTEXT_STATE_FPSAVED 0x01
#define OS_CONTEXT_STATE_EXC     0x02

typedef struct OSContext {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    f64 fpr[32];
    u32 fpscr_pad;
    u32 fpscr;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    u32 psf_pad;
    f64 psf[32];
} OSContext;

typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSThreadLink OSThreadLink;
typedef struct OSMutex OSMutex;
typedef struct OSMutexQueue OSMutexQueue;
typedef struct OSMutexLink OSMutexLink;
typedef struct OSAlarm OSAlarm;

struct OSThreadQueue {
    OSThread* head;
    OSThread* tail;
};

struct OSThreadLink {
    OSThread* next;
    OSThread* prev;
};

struct OSMutexQueue {
    OSMutex* head;
    OSMutex* tail;
};

struct OSMutexLink {
    OSMutex* next;
    OSMutex* prev;
};

struct OSMutex {
    OSThreadQueue queue;
    OSThread* thread;
    s32 count;
    OSMutexLink link;
};

struct OSThread {
    OSContext context;
    u16 state;
    u16 attr;
    s32 suspend;
    OSPriority priority;
    OSPriority base;
    void* val;
    OSThreadQueue* queue;
    OSThreadLink link;
    OSThreadQueue queueJoin;
    OSMutex* mutex;
    OSMutexQueue queueMutex;
    OSThreadLink linkActive;
    u8* stackBase;
    u32* stackEnd;
    s32 error;
    void* specific[2];
};

typedef struct OSAlarm_s {
    void (*handler)(OSAlarm* alarm, OSContext* context);
    u32 tag;
    OSTime fire;
    OSAlarm* prev;
    OSAlarm* next;
    OSTime period;
    OSTime start;
    void* userData;
} OSAlarm_s;

typedef void (*OSSwitchThreadCallback)(OSThread* from, OSThread* to);

/* Extern symbols */
extern u8 _stack_addr[];
extern u8 _stack_end[];
extern u32 __OSFpscrEnableBits;
extern OSSwitchThreadCallback SwitchThreadCallback;
extern struct {
    u8 pad[0x40];
    u32 enabled;
} __OSThreadDebug;

/* Extern functions */
extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int level);
extern int OSEnableInterrupts(void);
extern void OSInitContext(OSContext* context, u32 pc, u32 sp);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern OSContext* OSGetCurrentContext(void);
extern void OSLoadContext(OSContext* context);
extern BOOL OSSaveContext(OSContext* context);
extern u32 OSGetStackPointer(void);
extern void __OSUnlockAllMutex(OSThread* thread);
extern void OSCreateAlarm(OSAlarm* alarm);
extern void OSSetAlarm(OSAlarm* alarm, OSTime tick, void (*handler)(OSAlarm*, OSContext*));
extern void OSCancelAlarm(OSAlarm* alarm);
extern void OSSetAlarmUserData(OSAlarm* alarm, void* userData);
extern void* OSGetAlarmUserData(const OSAlarm* alarm);

void OSInitThreadQueue(OSThreadQueue* queue);
void OSExitThread(void* val);
void OSSleepThread(OSThreadQueue* queue);
void OSWakeupThread(OSThreadQueue* queue);

/* Low-memory globals */
#define __OSActiveThreadQueue_head (*(OSThread**)0x800000DC)
#define __OSActiveThreadQueue_tail (*(OSThread**)0x800000E0)
#define __OSCurrentThread          (*(OSThread**)0x800000E4)
#define __OSFPUContext             (*(OSContext**)0x800000D8)

/* Static variables (order matches .bss and .sbss) */
static OSThreadQueue RunQueue[32];
static OSContext IdleContext;
static OSThread DefaultThread;

static volatile u32 RunQueueBits;
static volatile BOOL RunQueueHint;
static volatile s32 Reschedule;

/* Queue macros */
#define AddTail(queue, thread, link)            \
    do {                                        \
        OSThread* prev;                         \
        prev = (queue)->tail;                   \
        if (prev == 0) {                        \
            (queue)->head = (thread);           \
        } else {                                \
            prev->link.next = (thread);         \
        }                                       \
        (thread)->link.prev = prev;             \
        (thread)->link.next = 0;                \
        (queue)->tail = (thread);               \
    } while (0)

#define AddPrio(queue, thread, link)            \
    do {                                        \
        OSThread* prev;                         \
        OSThread* next;                         \
        for (next = (queue)->head;              \
             next != 0 && next->priority <= (thread)->priority; \
             next = next->link.next) {          \
        }                                       \
        if (next == 0) {                        \
            AddTail(queue, thread, link);       \
        } else {                                \
            (thread)->link.next = next;         \
            prev = next->link.prev;             \
            next->link.prev = (thread);         \
            (thread)->link.prev = prev;         \
            if (prev == 0) {                    \
                (queue)->head = (thread);       \
            } else {                            \
                prev->link.next = (thread);     \
            }                                   \
        }                                       \
    } while (0)

#define RemoveItem(queue, thread, link)         \
    do {                                        \
        OSThread* next;                         \
        OSThread* prev;                         \
        next = (thread)->link.next;             \
        prev = (thread)->link.prev;             \
        if (next == 0) {                        \
            (queue)->tail = prev;               \
        } else {                                \
            next->link.prev = prev;             \
        }                                       \
        if (prev == 0) {                        \
            (queue)->head = next;               \
        } else {                                \
            prev->link.next = next;             \
        }                                       \
    } while (0)

#define RemoveHead(queue, thread, link)         \
    do {                                        \
        OSThread* __next;                       \
        (thread) = (queue)->head;               \
        __next = (thread)->link.next;           \
        if (__next == 0) {                      \
            (queue)->tail = 0;                  \
        } else {                                \
            __next->link.prev = 0;              \
        }                                       \
        (queue)->head = __next;                 \
    } while (0)

void DefaultSwitchThreadCallback(OSThread* from, OSThread* to) {
    (void)from;
    (void)to;
}

static inline void SetRun(OSThread* thread) {
    thread->queue = &RunQueue[thread->priority];
    AddTail(thread->queue, thread, link);
    RunQueueBits |= 1u << (31 - thread->priority);
    RunQueueHint = TRUE;
}

void __OSThreadInit(void) {
    OSThread* thread = &DefaultThread;
    int prio;

    thread->state = OS_THREAD_STATE_RUNNING;
    thread->attr = OS_THREAD_ATTR_DETACH;
    thread->priority = thread->base = 16;
    thread->suspend = 0;
    thread->val = (void*)-1;
    thread->mutex = 0;
    thread->queueJoin.head = thread->queueJoin.tail = 0;
    thread->queueMutex.head = thread->queueMutex.tail = 0;

    __OSFPUContext = &thread->context;
    OSClearContext(&thread->context);
    OSSetCurrentContext(&thread->context);
    thread->stackBase = (u8*)_stack_addr;
    thread->stackEnd = (u32*)_stack_end;
    *thread->stackEnd = OS_THREAD_STACK_MAGIC;

    SwitchThreadCallback(__OSCurrentThread, thread);
    __OSCurrentThread = thread;

    {
        u32* sp = (u32*)OSGetStackPointer();
        u32* p = __OSCurrentThread->stackEnd + 1;
        for (; p < sp; p++) {
            *p = 0;
        }
    }

    RunQueueBits = 0;
    RunQueueHint = FALSE;
    for (prio = OS_PRIORITY_MIN; prio <= OS_PRIORITY_MAX; prio++) {
        RunQueue[prio].head = RunQueue[prio].tail = 0;
    }

    __OSActiveThreadQueue_head = __OSActiveThreadQueue_tail = 0;
    AddTail((OSThreadQueue*)0x800000DC, thread, linkActive);
    OSClearContext(&IdleContext);
    Reschedule = 0;
}

void OSInitThreadQueue(OSThreadQueue* queue) {
    queue->head = queue->tail = 0;
}

OSThread* OSGetCurrentThread(void) {
    return __OSCurrentThread;
}

s32 OSDisableScheduler(void) {
    BOOL enabled;
    s32 count;

    enabled = OSDisableInterrupts();
    count = Reschedule++;
    OSRestoreInterrupts(enabled);
    return count;
}

s32 OSEnableScheduler(void) {
    BOOL enabled;
    s32 count;

    enabled = OSDisableInterrupts();
    count = Reschedule--;
    OSRestoreInterrupts(enabled);
    return count;
}

#pragma dont_inline on
static void UnsetRun(OSThread* thread) {
    OSThreadQueue* queue;
    queue = thread->queue;
    RemoveItem(queue, thread, link);
    if (queue->head == 0) {
        RunQueueBits &= ~(1u << (31 - thread->priority));
    }
    thread->queue = 0;
}
#pragma dont_inline off

OSPriority __OSGetEffectivePriority(OSThread* thread) {
    OSPriority priority;
    OSMutex* mutex;
    OSThread* blocked;

    priority = thread->base;
    for (mutex = thread->queueMutex.head; mutex != 0; mutex = mutex->link.next) {
        blocked = mutex->queue.head;
        if (blocked != 0 && blocked->priority < priority) {
            priority = blocked->priority;
        }
    }
    return priority;
}

static OSThread* SetEffectivePriority(OSThread* thread, OSPriority priority) {
    switch (thread->state) {
    case OS_THREAD_STATE_READY:
        UnsetRun(thread);
        thread->priority = priority;
        SetRun(thread);
        break;
    case OS_THREAD_STATE_WAITING:
        RemoveItem(thread->queue, thread, link);
        thread->priority = priority;
        AddPrio(thread->queue, thread, link);
        if (thread->mutex != 0) {
            return thread->mutex->thread;
        }
        break;
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint = TRUE;
        thread->priority = priority;
        break;
    }
    return 0;
}

static inline OSPriority __GetEffPrio(OSThread* thread) {
    OSPriority priority;
    OSThread* blocked;
    OSMutex* mutex;

    priority = thread->base;
    for (mutex = thread->queueMutex.head; mutex != 0; mutex = mutex->link.next) {
        blocked = mutex->queue.head;
        if (blocked != 0 && blocked->priority < priority) {
            priority = blocked->priority;
        }
    }
    return priority;
}

void __OSPromoteThread(OSThread* thread, OSPriority priority) {
    do {
        if (thread->suspend > 0) {
            break;
        }
        if (thread->priority <= priority) {
            break;
        }
        thread = SetEffectivePriority(thread, priority);
    } while (thread != 0);
}

static OSThread* SelectThread(BOOL yield) {
    OSContext* currentContext;
    OSThread* currentThread;
    OSThread* nextThread;
    OSPriority priority;
    OSThreadQueue* queue;

    if (Reschedule > 0) {
        return 0;
    }

    currentContext = OSGetCurrentContext();
    currentThread = __OSCurrentThread;
    if (currentContext != &currentThread->context) {
        return 0;
    }

    if (currentThread != 0) {
        if (currentThread->state == OS_THREAD_STATE_RUNNING) {
            if (!yield) {
                priority = __cntlzw(RunQueueBits);
                if (currentThread->priority <= priority) {
                    return 0;
                }
            }
            currentThread->state = OS_THREAD_STATE_READY;
            SetRun(currentThread);
        }

        if (!(currentThread->context.state & OS_CONTEXT_STATE_EXC) &&
            OSSaveContext(&currentThread->context)) {
            return 0;
        }
    }

    if (RunQueueBits == 0) {
        SwitchThreadCallback(__OSCurrentThread, 0);
        __OSCurrentThread = 0;
        OSSetCurrentContext(&IdleContext);
        do {
            OSEnableInterrupts();
            while (RunQueueBits == 0) {
            }
            OSDisableInterrupts();
        } while (RunQueueBits == 0);
        OSClearContext(&IdleContext);
    }

    RunQueueHint = FALSE;
    priority = __cntlzw(RunQueueBits);
    queue = &RunQueue[priority];
    RemoveHead(queue, nextThread, link);
    if (queue->head == 0) {
        RunQueueBits &= ~(1u << (31 - priority));
    }
    nextThread->queue = 0;
    nextThread->state = OS_THREAD_STATE_RUNNING;
    SwitchThreadCallback(__OSCurrentThread, nextThread);
    __OSCurrentThread = nextThread;
    OSSetCurrentContext(&nextThread->context);
    OSLoadContext(&nextThread->context);
    return nextThread;
}

void __OSReschedule(void) {
    if (RunQueueHint) {
        SelectThread(FALSE);
    }
}

void OSYieldThread(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    SelectThread(TRUE);
    OSRestoreInterrupts(enabled);
}

BOOL OSCreateThread(OSThread* thread, void* (*func)(void*), void* param,
                    void* stack, u32 stackSize, OSPriority priority, u16 attr) {
    BOOL enabled;
    u32 sp;
    int i;

    if (priority < OS_PRIORITY_MIN || OS_PRIORITY_MAX < priority) {
        return FALSE;
    }

    thread->state = OS_THREAD_STATE_READY;
    thread->attr = (u16)(attr & OS_THREAD_ATTR_DETACH);
    thread->priority = thread->base = priority;
    thread->suspend = 1;
    thread->val = (void*)-1;
    thread->mutex = 0;
    OSInitThreadQueue(&thread->queueJoin);
    thread->queueMutex.head = thread->queueMutex.tail = 0;

    sp = (u32)stack & ~7u;
    *(u32*)(sp - 8) = 0;
    *(u32*)(sp - 4) = 0;
    OSInitContext(&thread->context, (u32)func, sp - 8);
    thread->context.lr = (u32)OSExitThread;
    thread->context.gpr[3] = (u32)param;
    thread->stackBase = (u8*)stack;
    thread->stackEnd = (u32*)((u8*)stack - stackSize);
    *thread->stackEnd = OS_THREAD_STACK_MAGIC;
    thread->error = 0;
    thread->specific[0] = 0;
    thread->specific[1] = 0;

    enabled = OSDisableInterrupts();
    if (__OSThreadDebug.enabled != 0) {
        thread->context.srr1 |= 0x900;
        thread->context.state |= OS_CONTEXT_STATE_FPSAVED;
        thread->context.fpscr = (__OSFpscrEnableBits & 0xF8) | 0x4;
        for (i = 0; i < 32; i++) {
            *(u64*)&thread->context.fpr[i] = 0xFFFFFFFFFFFFFFFFULL;
            *(u64*)&thread->context.psf[i] = 0xFFFFFFFFFFFFFFFFULL;
        }
    }
    AddTail((OSThreadQueue*)0x800000DC, thread, linkActive);
    OSRestoreInterrupts(enabled);
    return TRUE;
}

void OSExitThread(void* val) {
    OSThread* currentThread;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    currentThread = __OSCurrentThread;
    OSClearContext(&currentThread->context);
    if (currentThread->attr & OS_THREAD_ATTR_DETACH) {
        RemoveItem((OSThreadQueue*)0x800000DC, currentThread, linkActive);
        currentThread->state = OS_THREAD_STATE_EXITED;
    } else {
        currentThread->state = OS_THREAD_STATE_MORIBUND;
        currentThread->val = val;
    }
    __OSUnlockAllMutex(currentThread);
    OSWakeupThread(&currentThread->queueJoin);
    RunQueueHint = TRUE;
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

void OSCancelThread(OSThread* thread) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    OSCancelAlarm((OSAlarm*)thread); // wait: __OSCancelThreadMutex or similar
    switch (thread->state) {
    case OS_THREAD_STATE_READY:
        if (thread->suspend <= 0) {
            UnsetRun(thread);
        }
        break;
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint = TRUE;
        break;
    case OS_THREAD_STATE_WAITING:
        RemoveItem(thread->queue, thread, link);
        thread->queue = 0;
        if (thread->suspend <= 0 && thread->mutex != 0) {
            OSThread* owner = thread->mutex->thread;
            do {
                OSPriority prio;
                if (owner->suspend > 0) {
                    break;
                }
                prio = __GetEffPrio(owner);
                if (owner->priority == prio) {
                    break;
                }
                owner = SetEffectivePriority(owner, prio);
            } while (owner != 0);
        }
        break;
    default:
        OSRestoreInterrupts(enabled);
        return;
    }

    OSClearContext(&thread->context);
    if (thread->attr & OS_THREAD_ATTR_DETACH) {
        RemoveItem((OSThreadQueue*)0x800000DC, thread, linkActive);
        thread->state = OS_THREAD_STATE_EXITED;
    } else {
        thread->state = OS_THREAD_STATE_MORIBUND;
    }
    __OSUnlockAllMutex(thread);
    OSWakeupThread(&thread->queueJoin);
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

static inline BOOL IsThreadAlive(OSThread* thread) {
    OSThread* iter;
    if (thread->state == OS_THREAD_STATE_EXITED) {
        return FALSE;
    }
    for (iter = __OSActiveThreadQueue_head; iter != 0; iter = iter->linkActive.next) {
        if (thread == iter) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL OSJoinThread(OSThread* thread, void** val) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    if (!(thread->attr & OS_THREAD_ATTR_DETACH) &&
        thread->state != OS_THREAD_STATE_MORIBUND &&
        thread->queueJoin.head == 0) {
        OSSleepThread(&thread->queueJoin);
        if (!IsThreadAlive(thread)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }
    }

    if (thread->state == OS_THREAD_STATE_MORIBUND) {
        if (val != 0) {
            *val = thread->val;
        }
        RemoveItem((OSThreadQueue*)0x800000DC, thread, linkActive);
        thread->state = OS_THREAD_STATE_EXITED;
        OSRestoreInterrupts(enabled);
        return TRUE;
    }

    OSRestoreInterrupts(enabled);
    return FALSE;
}

void OSDetachThread(OSThread* thread) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    thread->attr |= OS_THREAD_ATTR_DETACH;
    if (thread->state == OS_THREAD_STATE_MORIBUND) {
        RemoveItem((OSThreadQueue*)0x800000DC, thread, linkActive);
        thread->state = OS_THREAD_STATE_EXITED;
    }
    OSWakeupThread(&thread->queueJoin);
    OSRestoreInterrupts(enabled);
}

s32 OSResumeThread(OSThread* thread) {
    BOOL enabled;
    s32 suspendCount;

    enabled = OSDisableInterrupts();
    suspendCount = thread->suspend--;
    if (thread->suspend < 0) {
        thread->suspend = 0;
    } else if (thread->suspend == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_READY:
            thread->priority = __OSGetEffectivePriority(thread);
            SetRun(thread);
            break;
        case OS_THREAD_STATE_WAITING:
            RemoveItem(thread->queue, thread, link);
            thread->priority = __OSGetEffectivePriority(thread);
            AddPrio(thread->queue, thread, link);
            if (thread->mutex != 0) {
                OSThread* owner = thread->mutex->thread;
                do {
                    OSPriority prio;
                    if (owner->suspend > 0) {
                        break;
                    }
                    prio = __GetEffPrio(owner);
                    if (owner->priority == prio) {
                        break;
                    }
                    owner = SetEffectivePriority(owner, prio);
                } while (owner != 0);
            }
            break;
        }
        __OSReschedule();
    }
    OSRestoreInterrupts(enabled);
    return suspendCount;
}

s32 OSSuspendThread(OSThread* thread) {
    BOOL enabled;
    s32 suspendCount;

    enabled = OSDisableInterrupts();
    suspendCount = thread->suspend++;
    if (suspendCount == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_RUNNING:
            RunQueueHint = TRUE;
            thread->state = OS_THREAD_STATE_READY;
            break;
        case OS_THREAD_STATE_READY:
            UnsetRun(thread);
            break;
        case OS_THREAD_STATE_WAITING:
            RemoveItem(thread->queue, thread, link);
            thread->priority = 32;
            AddTail(thread->queue, thread, link);
            if (thread->mutex != 0) {
                OSThread* owner = thread->mutex->thread;
                do {
                    OSPriority prio;
                    if (owner->suspend > 0) {
                        break;
                    }
                    prio = __GetEffPrio(owner);
                    if (owner->priority == prio) {
                        break;
                    }
                    owner = SetEffectivePriority(owner, prio);
                } while (owner != 0);
            }
            break;
        }
        __OSReschedule();
    }
    OSRestoreInterrupts(enabled);
    return suspendCount;
}

void OSSleepThread(OSThreadQueue* queue) {
    BOOL enabled;
    OSThread* currentThread;

    enabled = OSDisableInterrupts();
    currentThread = __OSCurrentThread;
    currentThread->state = OS_THREAD_STATE_WAITING;
    currentThread->queue = queue;
    AddPrio(queue, currentThread, link);
    RunQueueHint = TRUE;
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

void OSWakeupThread(OSThreadQueue* queue) {
    BOOL enabled;
    OSThread* thread;

    enabled = OSDisableInterrupts();
    while (queue->head != 0) {
        RemoveHead(queue, thread, link);
        thread->state = OS_THREAD_STATE_READY;
        if (thread->suspend <= 0) {
            SetRun(thread);
        }
    }
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

static void SleepAlarmHandler(OSAlarm* alarm, OSContext* context) {
    OSThread* thread = (OSThread*)OSGetAlarmUserData(alarm);
    if (IsThreadAlive(thread)) {
        OSResumeThread((OSThread*)OSGetAlarmUserData(alarm));
    }
}

void OSSleepTicks(OSTime ticks) {
    OSThread* currentThread;
    BOOL enabled;
    OSAlarm_s alarm;

    enabled = OSDisableInterrupts();
    currentThread = __OSCurrentThread;
    if (currentThread == 0) {
        OSRestoreInterrupts(enabled);
        return;
    }
    OSCreateAlarm((OSAlarm*)&alarm);
    OSSetAlarmUserData((OSAlarm*)&alarm, currentThread);
    OSSetAlarm((OSAlarm*)&alarm, ticks, SleepAlarmHandler);
    OSSuspendThread(currentThread);
    OSCancelAlarm((OSAlarm*)&alarm);
    OSRestoreInterrupts(enabled);
}
