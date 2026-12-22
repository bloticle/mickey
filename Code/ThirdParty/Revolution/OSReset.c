typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef struct OSShutdownFunctionInfo OSShutdownFunctionInfo;
typedef BOOL (*OSShutdownFunction)(BOOL final, u32 event);

struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    OSShutdownFunctionInfo* next;
    OSShutdownFunctionInfo* prev;
};

typedef struct OSShutdownFunctionQueue {
    OSShutdownFunctionInfo* head;
    OSShutdownFunctionInfo* tail;
} OSShutdownFunctionQueue;

typedef struct OSThread {
    u8 _pad0[0x2C8];
    u16 state;
    u8 _pad1[0x2FC - 0x2CA];
    struct OSThread* nextActive;
} OSThread;

typedef struct OSStateFlags {
    u8 checkSum[4];
    u8 lastApplication;
    u8 shutdown;
    u8 discState;
    u8 menuMode;
    u8 pad[0x18];
} OSStateFlags;

typedef struct OSNandbootInfo {
    u8 pad[0xE0];
} OSNandbootInfo;

typedef struct OSBootInfo2 {
    u32 dvd;
    u32 code;
} OSBootInfo2;

typedef struct OSExecParams {
    u8 type;
    u8 pad[1];
} OSExecParams;

/* Extern functions */
extern int OSDisableInterrupts(void);
extern void OSSetArenaLo(void* addr);
extern void OSSetArenaHi(void* addr);
extern void __OSExec(u32 bootDol, u32 resetCode, void* args);
extern BOOL __OSSyncSram(void);
extern void __OSStopAudioSystem(void);
extern BOOL __PADDisableRecalibration(BOOL disable);
extern void LCDisable(void);
extern void OSCancelThread(OSThread* thread);
extern void* memset(void* dst, int val, u32 n);
extern void __OSInitDVD(void);
extern u32 __OSCheckDVD(void);
extern void __OSGetExecParams(OSExecParams* params);
extern void __OSInitPlayRecord(void);
extern void __OSStopPlayRecord(void);
extern void __OSLaunchMenu(void);
extern void fn_805BC470(void);
extern void __OSStopSTM(void);
extern BOOL __OSReadStateFlags(OSStateFlags* flags);
extern BOOL __OSWriteStateFlags(OSStateFlags* flags);
extern u32 __OSGetDiscState(void);
extern BOOL __OSReadNandInfo(u32* out);
extern void __OSPrepareReset(void);
extern void __OSStartTime(void* out);
extern void __OSPlayTimeInit();
extern void __OSPlayTimeStop(void);
extern void __OSSTMReboot(void);
extern u32 __OSGetResetCode(void);
extern void __OSRebootToDol();
extern void __OSSTMShutdown(void);
extern void __OSSTMHotReset(void);
extern void __OSCheckStateEvent(void);
extern void __OSLaunchMenu(void);
extern int __OSIsPlayTimeExpired();
extern void* OSAllocFromMEM1ArenaLo(u32 size, u32 align);
extern BOOL __OSReadNandBootInfo();
extern BOOL __OSIsNandBoot(void);
extern void __OSInitNandBootArgs(OSNandbootInfo* info, u32* a, s32* b);
extern void __OSLaunchExpired(void);
extern void OSPanic(const char* file, int line, const char* msg, ...);

/* Extern globals */
extern BOOL __OSInNandBoot;
#define __OSInIPL __OSInNandBoot
extern BOOL __OSInReboot;
#define __OSInNandBoot_ref __OSInReboot
extern OSThread* __OSActiveThreadQueue_head;

/* Static globals (order matches .sdata/.sbss r13 offsets) */
OSShutdownFunctionQueue ShutdownFunctionQueue;
BOOL lbl_806FD474;
#define __OSIsReturnToMenu lbl_806FD474
u32 SaveBootDol;
u32 SaveEnd;
u32 SaveStart;
extern u32 lbl_806FD420;
#define SaveMagic lbl_806FD420

typedef struct ResetInfo {
    u32 valid;
    u32 resetCode;
    u32 pad;
} ResetInfo;

extern ResetInfo __OSRebootParams;
#define __OSResetInfo __OSRebootParams

#define OS_RESET_SHUTDOWN 1
#define OS_RESET_RESTART  2
#define OS_RESET_HOTRESET 4
#define OS_RESET_RETURNTOMENU 5

static inline void __OSDoHotReset(void) {
    if (__OSInIPL || __OSInNandBoot_ref) {
        __OSCheckStateEvent();
    }
    __OSSTMHotReset();
    OSPanic("OSReset.c", 0x40A, "__OSHotReset(): Falied to reset system.\n");
}

static inline void __OSReturnToMenuInner(void) {
    __OSDoHotReset();
    OSPanic("OSReset.c", 0x3F2, "__OSReturnToMenu(): Falied to boot system menu.\n");
}

#pragma dont_inline on
void __OSReboot(u32 resetCode, u32 bootDol) {
    u32 args;

    OSDisableInterrupts();
    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);
    args = 0;
    SaveMagic = *(u32*)0x80003194;
    __OSExec(bootDol, 0x80000000 | resetCode, &args);
}
#pragma dont_inline off

void OSGetSaveRegion(u32* start, u32* end) {
    *start = SaveStart;
    *end = SaveEnd;
}

void OSRegisterShutdownFunction(OSShutdownFunctionInfo* info) {
    OSShutdownFunctionInfo* iter;

    for (iter = ShutdownFunctionQueue.head;
         iter != 0 && iter->priority <= info->priority;
         iter = iter->next) {
    }

    if (iter == 0) {
        OSShutdownFunctionInfo* tail = ShutdownFunctionQueue.tail;
        if (tail == 0) {
            ShutdownFunctionQueue.head = info;
        } else {
            tail->next = info;
        }
        info->prev = tail;
        info->next = 0;
        ShutdownFunctionQueue.tail = info;
    } else {
        info->next = iter;
        {
            OSShutdownFunctionInfo* prev = iter->prev;
            iter->prev = info;
            info->prev = prev;
            if (prev == 0) {
                ShutdownFunctionQueue.head = info;
            } else {
                prev->next = info;
            }
        }
    }
}

BOOL __OSCallShutdownFunctions(BOOL final, u32 event) {
    OSShutdownFunctionInfo* iter;
    u32 priority = 0;
    BOOL err = FALSE;

    for (iter = ShutdownFunctionQueue.head; iter != 0; iter = iter->next) {
        if (err && priority != iter->priority) {
            break;
        }
        err |= !iter->func(final, event);
        priority = iter->priority;
    }
    err |= !__OSSyncSram();
    return err ? FALSE : TRUE;
}

void __OSShutdownDevices(u32 event) {
    OSThread* thread;
    OSThread* next;
    BOOL padEnabled;
    BOOL doNotStop;

    switch (event) {
    case 0:
    case 5:
    case 6:
        doNotStop = FALSE;
        break;
    default:
        doNotStop = TRUE;
        break;
    }

    __OSStopAudioSystem();
    if (!doNotStop) {
        padEnabled = __PADDisableRecalibration(TRUE);
    }

    while (!__OSCallShutdownFunctions(FALSE, event)) {
    }
    while (!__OSSyncSram()) {
    }

    OSDisableInterrupts();
    __OSCallShutdownFunctions(TRUE, event);
    LCDisable();

    if (!doNotStop) {
        __PADDisableRecalibration(padEnabled);
    }

    for (thread = *(OSThread**)0x800000DC; thread != 0; thread = next) {
        next = thread->nextActive;
        if ((int)thread->state == 1 || (int)thread->state == 4) {
            OSCancelThread(thread);
        }
    }
}

static inline u8 GetDiscState(u8 prev) {
    if (__OSGetDiscState() != 2) {
        return 3;
    }
    if (prev == 1) {
        u32 val;
        if (__OSReadNandInfo(&val) && val == 0) {
            return 1;
        }
    }
    return 2;
}

void __OSShutdownSystem(void) {
    u32 time[2];
    OSStateFlags state;
    OSExecParams params;
    u8 prevDisc;

    memset(&params, 0, 2);
    __OSInitDVD();
    while (__OSCheckDVD() == 1) {
    }
    __OSGetExecParams(&params);
    __OSInitPlayRecord();
    __OSStopSTM();
    fn_805BC470();
    __OSReadStateFlags(&state);
    prevDisc = state.discState;
    state.discState = GetDiscState(prevDisc);
    if (params.type == 1) {
        state.shutdown = 5;
    } else {
        state.shutdown = 1;
    }
    __OSPrepareReset();
    __OSWriteStateFlags(&state);
    __OSStartTime(time);

    if (params.type == 1) {
        __OSIsReturnToMenu = TRUE;
        __OSPlayTimeInit();
        __OSShutdownDevices(5);
        __OSPlayTimeStop();
        __OSLaunchMenu();
    } else {
        __OSPlayTimeInit();
        __OSShutdownDevices(2);
        __OSSTMReboot();
    }
}

void OSRestart(u32 resetCode) {
    u32 code = __OSGetResetCode();

    __OSInitPlayRecord();
    __OSStopSTM();
    if ((code & 0xFF) == 0x81) {
        __OSPlayTimeInit();
        __OSShutdownDevices(4);
        __OSPlayTimeStop();
        __OSRebootToDol(resetCode);
    } else if ((code & 0xFF) == 0x80) {
        __OSPlayTimeInit();
        __OSShutdownDevices(4);
        __OSPlayTimeStop();
        __OSReboot(resetCode, SaveBootDol);
    }
    __OSPlayTimeInit();
    __OSShutdownDevices(1);
    __OSDoHotReset();
}

static void ReturnToMenu(u8 menuMode) {
    OSStateFlags state;
    OSNandbootInfo* info;
    u8 prevDisc;

    __OSInitPlayRecord();
    __OSStopSTM();
    fn_805BC470();
    __OSReadStateFlags(&state);
    prevDisc = state.discState;
    state.discState = GetDiscState(prevDisc);
    state.shutdown = 3;
    state.menuMode = menuMode;
    __OSPrepareReset();
    __OSWriteStateFlags(&state);
    OSSetArenaLo((void*)0x81280000);
    OSSetArenaHi((void*)0x812F0000);

    if (__OSIsPlayTimeExpired()) {
        OSStateFlags sf;
        __OSReadStateFlags(&sf);
        sf.discState = 2;
        sf.shutdown = 3;
        __OSPrepareReset();
        __OSWriteStateFlags(&sf);
        __OSLaunchMenu();
        __OSPlayTimeInit();
        __OSSTMShutdown();
        __OSReturnToMenuInner();
    }

    info = (OSNandbootInfo*)OSAllocFromMEM1ArenaLo(sizeof(OSNandbootInfo), 0x20);
    if (info == 0) {
        OSStateFlags sf;
        __OSReadStateFlags(&sf);
        sf.discState = 2;
        sf.shutdown = 3;
        __OSPrepareReset();
        __OSWriteStateFlags(&sf);
        __OSLaunchMenu();
        __OSPlayTimeInit();
        __OSSTMShutdown();
        __OSReturnToMenuInner();
    }

    memset(info, 0, sizeof(OSNandbootInfo));
    if (!__OSReadNandBootInfo(0, info) && __OSIsNandBoot()) {
        u32 a = 0;
        s32 b = -1;
        __OSGetPlayTime(info, &a, &b);
        if (b == 0) {
            __OSWriteExpiredFlagIfSet();
        }
    }

    __OSPlayTimeInit();
    __OSShutdownDevices(5);
    __OSPlayTimeStop();
    __OSLaunchMenu();
    __OSPlayTimeInit();
    __OSSTMShutdown();
    __OSDoHotReset();
}

void OSReturnToMenu(void) {
    ReturnToMenu(0);
    OSPanic("OSReset.c", 0x37F, "OSReturnToMenu(): Falied to boot system menu.\n");
}

void OSReturnToDataManager(void) {
    ReturnToMenu(1);
    OSPanic("OSReset.c", 0x391, "OSReturnToDataManager(): Falied to boot system menu.\n");
}

void __OSReturnToMenuForError(void) {
    OSStateFlags state;

    __OSReadStateFlags(&state);
    state.discState = 2;
    state.shutdown = 3;
    __OSPrepareReset();
    __OSWriteStateFlags(&state);
    __OSLaunchMenu();
    __OSPlayTimeInit();
    __OSSTMShutdown();
    __OSReturnToMenuInner();
}

void fn_805A12A0(void) {
    __OSDoHotReset();
}

u32 OSGetResetCode(void) {
    if (__OSResetInfo.valid != 0) {
        return __OSResetInfo.resetCode | 0x80000000;
    }
    return (*(volatile u32*)0xCC003024) >> 3;
}

extern void __OSLaunchSetting(const char* path);
void OSReturnToSetting(u32 flag) {
    switch (flag) {
    case 0: __OSLaunchSetting("Calendar/Calendar_index.html"); break;
    case 1: __OSLaunchSetting("Display/Display_index.html"); break;
    case 2: __OSLaunchSetting("Sound/Sound_index.html"); break;
    case 3: __OSLaunchSetting("Parental_Control/Parental_Control_index.html"); break;
    case 4: __OSLaunchSetting("Internet/Internet_index.html"); break;
    case 5: __OSLaunchSetting("WiiConnect24/Wiiconnect24_index.html"); break;
    case 6: __OSLaunchSetting("Update/Update_index.html"); break;
    default:
        OSPanic("OSReset.c", 0x410, "OSReturnToSetting(): You can't specify %d.  \n", flag);
        break;
    }
}

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu) {
    OSPanic("OSReset.c", 0x4A1, "OSResetSystem() is obsoleted. It doesn't work any longer.\n");
}

void OSSetBootDol(void) {
    OSPanic("OSReset.c", 0x4B0, "OSSetBootDol() is obsoleted. It doesn't work any longer.\n");
}
