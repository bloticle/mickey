typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;
typedef int BOOL;
typedef s64 OSTime;
typedef u32 OSTick;

#define TRUE 1
#define FALSE 0
#define NULL 0

typedef struct OSContext {
    char pad[0x2C8];
} OSContext;

typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* context);

struct OSAlarm {
    OSAlarmHandler handler; // 0x00
    u32 tag;                // 0x04
    OSTime fire;            // 0x08
    OSAlarm* prev;          // 0x10
    OSAlarm* next;          // 0x14
    OSTime period;          // 0x18
    OSTime start;           // 0x20
    void* userData;         // 0x28
};

typedef struct OSAlarmQueue {
    OSAlarm* head;
    OSAlarm* tail;
} OSAlarmQueue;

typedef BOOL (*OSShutdownFunction)(BOOL final, u32 event);
typedef struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    struct OSShutdownFunctionInfo* next;
    struct OSShutdownFunctionInfo* prev;
} OSShutdownFunctionInfo;

extern void* __OSGetExceptionHandler(u8 exception);
extern void __OSSetExceptionHandler(u8 exception, void* handler);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo* info);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern OSTime __OSGetSystemTime(void);
extern OSTime __OSTimeToSystemTime(OSTime time);
extern void PPCMtdec(u32 val);
extern void OSLoadContext(OSContext* context);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void __OSReschedule(void);
extern BOOL __DVDTestAlarm(OSAlarm* alarm);

static void DecrementerExceptionHandler(u8 exception, OSContext* context);
static BOOL OnReset(BOOL final, u32 event);

static OSAlarmQueue AlarmQueue;
static OSShutdownFunctionInfo ShutdownFunctionInfo = { OnReset, 0xFFFFFFFF };

static inline void SetTimer(OSAlarm* alarm) {
    OSTime delta = alarm->fire - __OSGetSystemTime();
    if (delta < 0) {
        PPCMtdec(0);
    } else if (delta < 0x80000000LL) {
        PPCMtdec((u32)delta);
    } else {
        PPCMtdec(0x7FFFFFFF);
    }
}

void __OSInitAlarm(void) {
    if (__OSGetExceptionHandler(8) != DecrementerExceptionHandler) {
        AlarmQueue.head = AlarmQueue.tail = NULL;
        __OSSetExceptionHandler(8, DecrementerExceptionHandler);
        OSRegisterShutdownFunction(&ShutdownFunctionInfo);
    }
}

void OSCreateAlarm(OSAlarm* alarm) {
    alarm->handler = NULL;
    alarm->tag = 0;
}

static void InsertAlarm(OSAlarm* alarm, OSTime fire, OSAlarmHandler handler) {
    OSAlarm* next;
    OSAlarm* prev;

    if (alarm->period > 0) {
        OSTime time = __OSGetSystemTime();
        fire = alarm->start;
        if (alarm->start < time) {
            fire += alarm->period * ((time - alarm->start) / alarm->period + 1);
        }
    }

    alarm->handler = handler;
    alarm->fire = fire;

    for (next = AlarmQueue.head; next; next = next->next) {
        if (next->fire <= fire) {
            continue;
        }

        alarm->prev = next->prev;
        next->prev = alarm;
        alarm->next = next;
        prev = alarm->prev;
        if (prev) {
            prev->next = alarm;
        } else {
            AlarmQueue.head = alarm;
            SetTimer(alarm);
        }
        return;
    }

    alarm->next = NULL;
    prev = AlarmQueue.tail;
    AlarmQueue.tail = alarm;
    alarm->prev = prev;
    if (prev) {
        prev->next = alarm;
    } else {
        AlarmQueue.head = AlarmQueue.tail = alarm;
        SetTimer(alarm);
    }
}

void OSSetAlarm(OSAlarm* alarm, OSTime tick, OSAlarmHandler handler) {
    BOOL enabled = OSDisableInterrupts();
    alarm->period = 0;
    InsertAlarm(alarm, __OSGetSystemTime() + tick, handler);
    OSRestoreInterrupts(enabled);
}

void OSSetPeriodicAlarm(OSAlarm* alarm, OSTime start, OSTime period, OSAlarmHandler handler) {
    BOOL enabled = OSDisableInterrupts();
    alarm->period = period;
    alarm->start = __OSTimeToSystemTime(start);
    InsertAlarm(alarm, 0, handler);
    OSRestoreInterrupts(enabled);
}

void OSCancelAlarm(OSAlarm* alarm) {
    OSAlarm* next;
    BOOL enabled;

    enabled = OSDisableInterrupts();

    if (alarm->handler == NULL) {
        OSRestoreInterrupts(enabled);
        return;
    }

    next = alarm->next;
    if (next == NULL) {
        AlarmQueue.tail = alarm->prev;
    } else {
        next->prev = alarm->prev;
    }

    if (alarm->prev) {
        alarm->prev->next = next;
    } else {
        AlarmQueue.head = next;
        if (next) {
            SetTimer(next);
        }
    }

    alarm->handler = NULL;
    OSRestoreInterrupts(enabled);
}

static void DecrementerExceptionCallback(u8 exception, OSContext* context) {
    OSAlarm* alarm;
    OSAlarm* next;
    OSAlarmHandler handler;
    OSTime time;
    OSContext exceptionContext;

    time = __OSGetSystemTime();
    alarm = AlarmQueue.head;
    if (alarm == NULL) {
        OSLoadContext(context);
    }

    if (time < alarm->fire) {
        SetTimer(alarm);
        OSLoadContext(context);
    }

    next = alarm->next;
    AlarmQueue.head = next;
    if (next == NULL) {
        AlarmQueue.tail = NULL;
    } else {
        next->prev = NULL;
    }

    handler = alarm->handler;
    alarm->handler = NULL;
    if (alarm->period > 0) {
        InsertAlarm(alarm, 0, handler);
    }

    if (AlarmQueue.head) {
        SetTimer(AlarmQueue.head);
    }

    OSDisableScheduler();
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    handler(alarm, context);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
    OSEnableScheduler();
    __OSReschedule();
    OSLoadContext(context);
}

static asm void DecrementerExceptionHandler(register u8 exception, register OSContext* context) {
    nofralloc
    stw r0, 0x00(context)
    stw r1, 0x04(context)
    stw r2, 0x08(context)
    stmw r6, 0x18(context)
    mfspr r0, 0x391
    stw r0, 0x1A8(context)
    mfspr r0, 0x392
    stw r0, 0x1AC(context)
    mfspr r0, 0x393
    stw r0, 0x1B0(context)
    mfspr r0, 0x394
    stw r0, 0x1B4(context)
    mfspr r0, 0x395
    stw r0, 0x1B8(context)
    mfspr r0, 0x396
    stw r0, 0x1BC(context)
    mfspr r0, 0x397
    stw r0, 0x1C0(context)
    stwu r1, -8(r1)
    b DecrementerExceptionCallback
}

static BOOL OnReset(BOOL final, u32 event) {
    OSAlarm* alarm;
    OSAlarm* next;

    if (final) {
        for (alarm = AlarmQueue.head, next = alarm ? alarm->next : NULL;
             alarm;
             alarm = next, next = alarm ? alarm->next : NULL) {
            if (__DVDTestAlarm(alarm) == FALSE) {
                OSCancelAlarm(alarm);
            }
        }
    }

    return TRUE;
}

void OSSetAlarmUserData(OSAlarm* alarm, void* userData) {
    alarm->userData = userData;
}

void* OSGetAlarmUserData(const OSAlarm* alarm) {
    return alarm->userData;
}

void OSSetAlarmTag(OSAlarm* alarm, u32 tag) {
    alarm->userData = (void*)tag;
    alarm->tag = 0xFFFFFFFF;
}

void OSCancelAlarms(u32 tag) {
    OSAlarm* alarm;
    BOOL enabled;
    OSAlarm* next;

    enabled = OSDisableInterrupts();

    for (alarm = AlarmQueue.head, next = alarm ? alarm->next : NULL;
         alarm;
         alarm = next, next = alarm ? alarm->next : NULL) {
        if ((alarm->tag == 0xFFFFFFFF) && (alarm->userData == (void*)tag)) {
            OSCancelAlarm(alarm);
        }
    }

    OSRestoreInterrupts(enabled);
}
