typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed short s16;
typedef signed long s32;
typedef signed long long s64;
typedef int BOOL;
typedef u32 OSInterruptMask;
typedef s16 __OSInterrupt;

#define TRUE 1
#define FALSE 0
#define NULL 0

#define __PIRegs   ((volatile u32*)0xCC003000)
#define __MEMRegs  ((volatile u16*)0xCC004000)
#define __DSPRegs  ((volatile u16*)0xCC005000)
#define __EXIRegs  ((volatile u32*)0xCD006800)
#define __AIRegs   ((volatile u32*)0xCD006C00)
#define __ACRRegs  ((volatile u32*)0xCD000000)

#define OS_INTERRUPTMASK_MEM_0        (0x80000000u >> 0)
#define OS_INTERRUPTMASK_MEM_1        (0x80000000u >> 1)
#define OS_INTERRUPTMASK_MEM_2        (0x80000000u >> 2)
#define OS_INTERRUPTMASK_MEM_3        (0x80000000u >> 3)
#define OS_INTERRUPTMASK_MEM_ADDRESS  (0x80000000u >> 4)
#define OS_INTERRUPTMASK_MEM          (OS_INTERRUPTMASK_MEM_0 | OS_INTERRUPTMASK_MEM_1 | OS_INTERRUPTMASK_MEM_2 | OS_INTERRUPTMASK_MEM_3 | OS_INTERRUPTMASK_MEM_ADDRESS)

#define OS_INTERRUPTMASK_DSP_AI       (0x80000000u >> 5)
#define OS_INTERRUPTMASK_DSP_ARAM     (0x80000000u >> 6)
#define OS_INTERRUPTMASK_DSP_DSP      (0x80000000u >> 7)
#define OS_INTERRUPTMASK_DSP          (OS_INTERRUPTMASK_DSP_AI | OS_INTERRUPTMASK_DSP_ARAM | OS_INTERRUPTMASK_DSP_DSP)

#define OS_INTERRUPTMASK_AI_AI        (0x80000000u >> 8)
#define OS_INTERRUPTMASK_AI           (OS_INTERRUPTMASK_AI_AI)

#define OS_INTERRUPTMASK_EXI_0_EXI    (0x80000000u >> 9)
#define OS_INTERRUPTMASK_EXI_0_TC     (0x80000000u >> 10)
#define OS_INTERRUPTMASK_EXI_0_EXT    (0x80000000u >> 11)
#define OS_INTERRUPTMASK_EXI_0        (OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_0_TC | OS_INTERRUPTMASK_EXI_0_EXT)

#define OS_INTERRUPTMASK_EXI_1_EXI    (0x80000000u >> 12)
#define OS_INTERRUPTMASK_EXI_1_TC     (0x80000000u >> 13)
#define OS_INTERRUPTMASK_EXI_1_EXT    (0x80000000u >> 14)
#define OS_INTERRUPTMASK_EXI_1        (OS_INTERRUPTMASK_EXI_1_EXI | OS_INTERRUPTMASK_EXI_1_TC | OS_INTERRUPTMASK_EXI_1_EXT)

#define OS_INTERRUPTMASK_EXI_2_EXI    (0x80000000u >> 15)
#define OS_INTERRUPTMASK_EXI_2_TC     (0x80000000u >> 16)
#define OS_INTERRUPTMASK_EXI_2        (OS_INTERRUPTMASK_EXI_2_EXI | OS_INTERRUPTMASK_EXI_2_TC)

#define OS_INTERRUPTMASK_EXI          (OS_INTERRUPTMASK_EXI_0 | OS_INTERRUPTMASK_EXI_1 | OS_INTERRUPTMASK_EXI_2)

#define OS_INTERRUPTMASK_PI_CP        (0x80000000u >> 17)
#define OS_INTERRUPTMASK_PI_PE_TOKEN  (0x80000000u >> 18)
#define OS_INTERRUPTMASK_PI_PE_FINISH (0x80000000u >> 19)
#define OS_INTERRUPTMASK_PI_SI        (0x80000000u >> 20)
#define OS_INTERRUPTMASK_PI_DI        (0x80000000u >> 21)
#define OS_INTERRUPTMASK_PI_RSW       (0x80000000u >> 22)
#define OS_INTERRUPTMASK_PI_ERROR     (0x80000000u >> 23)
#define OS_INTERRUPTMASK_PI_VI        (0x80000000u >> 24)
#define OS_INTERRUPTMASK_PI_DEBUG     (0x80000000u >> 25)
#define OS_INTERRUPTMASK_PI_HSP       (0x80000000u >> 26)
#define OS_INTERRUPTMASK_PI_ACR       (0x80000000u >> 27)
#define OS_INTERRUPTMASK_PI_PE        (OS_INTERRUPTMASK_PI_PE_TOKEN | OS_INTERRUPTMASK_PI_PE_FINISH)
#define OS_INTERRUPTMASK_PI           (OS_INTERRUPTMASK_PI_CP | OS_INTERRUPTMASK_PI_PE | OS_INTERRUPTMASK_PI_SI | OS_INTERRUPTMASK_PI_DI | OS_INTERRUPTMASK_PI_RSW | OS_INTERRUPTMASK_PI_ERROR | OS_INTERRUPTMASK_PI_VI | OS_INTERRUPTMASK_PI_DEBUG | OS_INTERRUPTMASK_PI_HSP | OS_INTERRUPTMASK_PI_ACR)

typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, void* context);

static __OSInterruptHandler* InterruptHandlerTable;

s64 __OSLastInterruptTime;
__OSInterrupt __OSLastInterrupt;
u32 __OSLastInterruptSrr0;

#define OS_GLOBAL_MASK   (*(OSInterruptMask*)0x800000C4)
#define OS_LOCAL_MASK    (*(OSInterruptMask*)0x800000C8)

extern void* memset(void* dst, int val, unsigned long n);
extern void __OSSetExceptionHandler(u8 exception, void* handler);
extern void OSLoadContext(void* context);
extern s64 OSGetTime(void);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void __OSReschedule(void);

static void ExternalInterruptHandler(u8 exception, void* context);

static OSInterruptMask InterruptPrioTable[] = {
    0x00000100,
    0x00000040,
    0xF8000000,
    0x00000200,
    0x00000080,
    0x00000010,
    0x00003000,
    0x00000020,
    0x03FF8C00,
    0x04000000,
    0x00004000,
    0xFFFFFFFF,
};

asm BOOL OSDisableInterrupts(void) {
    nofralloc
    mfmsr r3
    rlwinm r4, r3, 0, 17, 15
    mtmsr r4
    rlwinm r3, r3, 17, 31, 31
    blr
}

asm BOOL OSEnableInterrupts(void) {
    nofralloc
    mfmsr r3
    ori r4, r3, 0x8000
    mtmsr r4
    rlwinm r3, r3, 17, 31, 31
    blr
}

asm BOOL OSRestoreInterrupts(register BOOL level) {
    nofralloc
    cmpwi level, 0
    mfmsr r4
    beq disable
    ori r5, r4, 0x8000
    b write
disable:
    rlwinm r5, r4, 0, 17, 15
write:
    mtmsr r5
    rlwinm r3, r4, 17, 31, 31
    blr
}

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler) {
    __OSInterruptHandler oldHandler;

    oldHandler = InterruptHandlerTable[interrupt];
    InterruptHandlerTable[interrupt] = handler;
    return oldHandler;
}

__OSInterruptHandler __OSGetInterruptHandler(__OSInterrupt interrupt) {
    return InterruptHandlerTable[interrupt];
}

static u32 SetInterruptMask(OSInterruptMask mask, OSInterruptMask current);

void __OSInterruptInit(void) {
    InterruptHandlerTable = (__OSInterruptHandler*)0x80003040;
    memset(InterruptHandlerTable, 0, 32 * sizeof(__OSInterruptHandler));

    OS_GLOBAL_MASK = 0;
    OS_LOCAL_MASK = 0;

    __PIRegs[1] = 0xF0;
    __ACRRegs[13] = 0x40000000;

    {
        OSInterruptMask mask;
        OSInterruptMask prev;
        OSInterruptMask local;
        OSInterruptMask current;
        BOOL enabled;

        mask = 0xFFFFFFF0;
        enabled = OSDisableInterrupts();
        prev = OS_GLOBAL_MASK;
        local = OS_LOCAL_MASK;
        current = mask & ~(prev | local);
        mask |= prev;
        OS_GLOBAL_MASK = mask;
        {
            OSInterruptMask combined = mask | local;
            while (current != 0) {
                current = SetInterruptMask(current, combined);
            }
        }
        OSRestoreInterrupts(enabled);
    }

    __OSSetExceptionHandler(4, ExternalInterruptHandler);
}

static u32 SetInterruptMask(OSInterruptMask mask, OSInterruptMask current) {
    u32 reg;

    switch (__cntlzw(mask)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        reg = 0;
        if (!(current & OS_INTERRUPTMASK_MEM_0)) reg |= 0x0001;
        if (!(current & OS_INTERRUPTMASK_MEM_1)) reg |= 0x0002;
        if (!(current & OS_INTERRUPTMASK_MEM_2)) reg |= 0x0004;
        if (!(current & OS_INTERRUPTMASK_MEM_3)) reg |= 0x0008;
        if (!(current & OS_INTERRUPTMASK_MEM_ADDRESS)) reg |= 0x0010;
        __MEMRegs[14] = (u16)reg;
        mask &= ~OS_INTERRUPTMASK_MEM;
        break;
    case 5:
    case 6:
    case 7:
        reg = __DSPRegs[5];
        reg &= ~0x01F8;
        if (!(current & OS_INTERRUPTMASK_DSP_AI)) reg |= 0x0010;
        if (!(current & OS_INTERRUPTMASK_DSP_ARAM)) reg |= 0x0040;
        if (!(current & OS_INTERRUPTMASK_DSP_DSP)) reg |= 0x0100;
        __DSPRegs[5] = (u16)reg;
        mask &= ~OS_INTERRUPTMASK_DSP;
        break;
    case 8:
        reg = __AIRegs[0];
        reg &= ~0x002C;
        if (!(current & OS_INTERRUPTMASK_AI_AI)) reg |= 0x0004;
        __AIRegs[0] = reg;
        mask &= ~OS_INTERRUPTMASK_AI;
        break;
    case 9:
    case 10:
    case 11:
        reg = __EXIRegs[0];
        reg &= ~0x2C0F;
        if (!(current & OS_INTERRUPTMASK_EXI_0_EXI)) reg |= 0x0001;
        if (!(current & OS_INTERRUPTMASK_EXI_0_TC)) reg |= 0x0004;
        if (!(current & OS_INTERRUPTMASK_EXI_0_EXT)) reg |= 0x0400;
        __EXIRegs[0] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_0;
        break;
    case 12:
    case 13:
    case 14:
        reg = __EXIRegs[5];
        reg &= ~0x0C0F;
        if (!(current & OS_INTERRUPTMASK_EXI_1_EXI)) reg |= 0x0001;
        if (!(current & OS_INTERRUPTMASK_EXI_1_TC)) reg |= 0x0004;
        if (!(current & OS_INTERRUPTMASK_EXI_1_EXT)) reg |= 0x0400;
        __EXIRegs[5] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_1;
        break;
    case 15:
    case 16:
        reg = __EXIRegs[10];
        reg &= ~0x000F;
        if (!(current & OS_INTERRUPTMASK_EXI_2_EXI)) reg |= 0x0001;
        if (!(current & OS_INTERRUPTMASK_EXI_2_TC)) reg |= 0x0004;
        __EXIRegs[10] = reg;
        mask &= ~OS_INTERRUPTMASK_EXI_2;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
        reg = 0xF0;
        if (!(current & OS_INTERRUPTMASK_PI_CP)) reg |= 0x0800;
        if (!(current & OS_INTERRUPTMASK_PI_SI)) reg |= 0x0008;
        if (!(current & OS_INTERRUPTMASK_PI_DI)) reg |= 0x0004;
        if (!(current & OS_INTERRUPTMASK_PI_RSW)) reg |= 0x0002;
        if (!(current & OS_INTERRUPTMASK_PI_ERROR)) reg |= 0x0001;
        if (!(current & OS_INTERRUPTMASK_PI_VI)) reg |= 0x0100;
        if (!(current & OS_INTERRUPTMASK_PI_DEBUG)) reg |= 0x1000;
        if (!(current & OS_INTERRUPTMASK_PI_PE_TOKEN)) reg |= 0x0200;
        if (!(current & OS_INTERRUPTMASK_PI_PE_FINISH)) reg |= 0x0400;
        if (!(current & OS_INTERRUPTMASK_PI_HSP)) reg |= 0x2000;
        if (!(current & OS_INTERRUPTMASK_PI_ACR)) reg |= 0x4000;
        __PIRegs[1] = reg;
        mask &= ~OS_INTERRUPTMASK_PI;
        break;
    }

    return mask;
}

OSInterruptMask __OSMaskInterrupts(OSInterruptMask global) {
    BOOL enabled;
    OSInterruptMask prev;
    OSInterruptMask local;
    OSInterruptMask mask;

    enabled = OSDisableInterrupts();
    prev = OS_GLOBAL_MASK;
    local = OS_LOCAL_MASK;
    mask = global & ~(prev | local);
    global |= prev;
    OS_GLOBAL_MASK = global;
    while (mask != 0) {
        mask = SetInterruptMask(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask global) {
    BOOL enabled;
    OSInterruptMask prev;
    OSInterruptMask local;
    OSInterruptMask mask;

    enabled = OSDisableInterrupts();
    prev = OS_GLOBAL_MASK;
    local = OS_LOCAL_MASK;
    mask = global & (prev | local);
    global = prev & ~global;
    OS_GLOBAL_MASK = global;
    while (mask != 0) {
        mask = SetInterruptMask(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

void __OSDispatchInterrupt(u8 exception, void* context) {
    u32 intsr;
    u32 intmr;
    OSInterruptMask cause;
    OSInterruptMask unmasked;
    OSInterruptMask* prio;
    __OSInterrupt interrupt;
    __OSInterruptHandler handler;

    intsr = __PIRegs[0];
    intmr = __PIRegs[1];
    intsr &= ~0x00010000;

    if (intsr == 0 || (intsr & intmr) == 0) {
        OSLoadContext(context);
    }

    cause = 0;

    if (intsr & 0x00000080) {
        u32 reg = __MEMRegs[15];
        if (reg & 0x0001) cause |= OS_INTERRUPTMASK_MEM_0;
        if (reg & 0x0002) cause |= OS_INTERRUPTMASK_MEM_1;
        if (reg & 0x0004) cause |= OS_INTERRUPTMASK_MEM_2;
        if (reg & 0x0008) cause |= OS_INTERRUPTMASK_MEM_3;
        if (reg & 0x0010) cause |= OS_INTERRUPTMASK_MEM_ADDRESS;
    }

    if (intsr & 0x00000040) {
        u32 reg = __DSPRegs[5];
        if (reg & 0x0008) cause |= OS_INTERRUPTMASK_DSP_AI;
        if (reg & 0x0020) cause |= OS_INTERRUPTMASK_DSP_ARAM;
        if (reg & 0x0080) cause |= OS_INTERRUPTMASK_DSP_DSP;
    }

    if (intsr & 0x00000020) {
        u32 reg = __AIRegs[0];
        if (reg & 0x0008) cause |= OS_INTERRUPTMASK_AI_AI;
    }

    if (intsr & 0x00000010) {
        u32 reg = __EXIRegs[0];
        if (reg & 0x0002) cause |= OS_INTERRUPTMASK_EXI_0_EXI;
        if (reg & 0x0008) cause |= OS_INTERRUPTMASK_EXI_0_TC;
        if (reg & 0x0800) cause |= OS_INTERRUPTMASK_EXI_0_EXT;
        reg = __EXIRegs[5];
        if (reg & 0x0002) cause |= OS_INTERRUPTMASK_EXI_1_EXI;
        if (reg & 0x0008) cause |= OS_INTERRUPTMASK_EXI_1_TC;
        if (reg & 0x0800) cause |= OS_INTERRUPTMASK_EXI_1_EXT;
        reg = __EXIRegs[10];
        if (reg & 0x0002) cause |= OS_INTERRUPTMASK_EXI_2_EXI;
        if (reg & 0x0008) cause |= OS_INTERRUPTMASK_EXI_2_TC;
    }

    if (intsr & 0x00002000) cause |= OS_INTERRUPTMASK_PI_HSP;
    if (intsr & 0x00001000) cause |= OS_INTERRUPTMASK_PI_DEBUG;
    if (intsr & 0x00000400) cause |= OS_INTERRUPTMASK_PI_PE_FINISH;
    if (intsr & 0x00000200) cause |= OS_INTERRUPTMASK_PI_PE_TOKEN;
    if (intsr & 0x00000100) cause |= OS_INTERRUPTMASK_PI_VI;
    if (intsr & 0x00000008) cause |= OS_INTERRUPTMASK_PI_SI;
    if (intsr & 0x00000004) cause |= OS_INTERRUPTMASK_PI_DI;
    if (intsr & 0x00000002) cause |= OS_INTERRUPTMASK_PI_RSW;
    if (intsr & 0x00000800) cause |= OS_INTERRUPTMASK_PI_CP;
    if (intsr & 0x00000001) cause |= OS_INTERRUPTMASK_PI_ERROR;
    if (intsr & 0x00004000) cause |= OS_INTERRUPTMASK_PI_ACR;

    unmasked = cause & ~(OS_GLOBAL_MASK | OS_LOCAL_MASK);
    if (unmasked) {
        for (prio = InterruptPrioTable; ; prio++) {
            if (unmasked & *prio) {
                interrupt = (__OSInterrupt)__cntlzw(unmasked & *prio);
                break;
            }
        }

        handler = __OSGetInterruptHandler(interrupt);
        if (handler) {
            if (interrupt > 4) {
                __OSLastInterrupt = interrupt;
                __OSLastInterruptTime = OSGetTime();
                __OSLastInterruptSrr0 = *(u32*)((u8*)context + 0x198);
            }
            OSDisableScheduler();
            handler(interrupt, context);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
    }

    OSLoadContext(context);
}

static asm void ExternalInterruptHandler(register u8 exception, register void* context) {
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
    b __OSDispatchInterrupt
}
