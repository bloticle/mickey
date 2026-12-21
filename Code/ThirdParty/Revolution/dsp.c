typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;
typedef s32 __OSInterrupt;
typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, void* context);
typedef void (*DSPCallback)(void* task);

#define NULL 0
#define FALSE 0
#define TRUE 1

#define __DSPRegs ((volatile u16*)0xCC005000)

#define __OS_INTERRUPT_DSP_DSP 7
#define OS_INTERRUPTMASK_DSP_DSP 0x01000000

#define DSP_TASK_STATE_INIT 0
#define DSP_TASK_STATE_RUN  1
#define DSP_TASK_FLAG_ATTACHED 1
#define DSP_TASK_FLAG_CANCEL   2

typedef struct STRUCT_DSP_TASK {
    volatile u32 state;
    volatile u32 priority;
    volatile u32 flags;
    u16* iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16* dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_vector;
    u16 dsp_init_vector;
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    struct STRUCT_DSP_TASK* next;
    struct STRUCT_DSP_TASK* prev;
    u32 t_context[2];
} DSPTaskInfo;

const char* __DSPVersion = "<< RVL_SDK - DSP \trelease build: Dec 11 2009 15:55:55 (0x4302_145) >>";

extern void OSRegisterVersion(const char* version);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern __OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);

extern void __DSP_debug_printf(const char* fmt, ...);
extern void __DSPHandler(__OSInterrupt interrupt, void* context);
extern void __DSP_boot_task(DSPTaskInfo* task);
extern void __DSP_insert_task(DSPTaskInfo* task);

static BOOL __DSP_init_flag;
extern BOOL __DSP_rude_task_pending;
extern DSPTaskInfo* __DSP_rude_task;
extern DSPTaskInfo* __DSP_tmp_task;
extern DSPTaskInfo* __DSP_last_task;
extern DSPTaskInfo* __DSP_first_task;
extern DSPTaskInfo* __DSP_curr_task;

u32 DSPCheckMailToDSP(void) {
    return (u32)(__DSPRegs[0] & 0x8000) >> 15;
}

u32 DSPCheckMailFromDSP(void) {
    return (u32)(__DSPRegs[2] & 0x8000) >> 15;
}

u32 DSPReadMailFromDSP(void) {
    return ((u32)__DSPRegs[2] << 16) | (u32)__DSPRegs[3];
}

void DSPSendMailToDSP(u32 mail) {
    __DSPRegs[0] = (u16)(mail >> 16);
    __DSPRegs[1] = (u16)(mail & 0xFFFF);
}

void DSPInit(void) {
    BOOL old;
    u16 tmp;

    __DSP_debug_printf("DSPInit(): Build Date: %s %s\n", "Dec 11 2009", "15:55:55");

    if (__DSP_init_flag == TRUE) {
        return;
    }

    OSRegisterVersion(__DSPVersion);

    old = OSDisableInterrupts();
    __OSSetInterruptHandler(__OS_INTERRUPT_DSP_DSP, __DSPHandler);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_DSP_DSP);

    tmp = __DSPRegs[5];
    tmp = (u16)((tmp & ~0x00A8) | 0x0800);
    __DSPRegs[5] = tmp;

    tmp = __DSPRegs[5];
    __DSPRegs[5] = (u16)(tmp & ~0x00AC);

    __DSP_tmp_task = NULL;
    __DSP_curr_task = NULL;
    __DSP_last_task = NULL;
    __DSP_first_task = NULL;
    __DSP_init_flag = TRUE;

    OSRestoreInterrupts(old);
}

BOOL DSPCheckInit(void) {
    return __DSP_init_flag;
}

DSPTaskInfo* DSPAddTask(DSPTaskInfo* task) {
    BOOL old = OSDisableInterrupts();

    __DSP_insert_task(task);
    task->state = DSP_TASK_STATE_INIT;
    task->flags = DSP_TASK_FLAG_ATTACHED;

    OSRestoreInterrupts(old);

    if (task == __DSP_first_task) {
        __DSP_boot_task(task);
    }

    return task;
}

DSPTaskInfo* DSPCancelTask(DSPTaskInfo* task) {
    BOOL old = OSDisableInterrupts();
    task->flags |= DSP_TASK_FLAG_CANCEL;
    OSRestoreInterrupts(old);
    return task;
}

DSPTaskInfo* DSPAssertTask(DSPTaskInfo* task) {
    BOOL old = OSDisableInterrupts();

    if (__DSP_curr_task == task) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = TRUE;
        OSRestoreInterrupts(old);
        return task;
    }

    if (task->priority < __DSP_curr_task->priority) {
        __DSP_rude_task = task;
        __DSP_rude_task_pending = TRUE;
        if (__DSP_curr_task->state == DSP_TASK_STATE_RUN) {
            BOOL old2 = OSDisableInterrupts();
            u16 tmp = __DSPRegs[5];
            tmp = (u16)((tmp & ~0x00A8) | 0x0002);
            __DSPRegs[5] = tmp;
            OSRestoreInterrupts(old2);
        }
        OSRestoreInterrupts(old);
        return task;
    }

    OSRestoreInterrupts(old);
    return NULL;
}
