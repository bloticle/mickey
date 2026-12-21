typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed short s16;
typedef signed long s32;
typedef int BOOL;

#define TRUE 1
#define FALSE 0
#define NULL 0

#define OS_PHYS_MEM1_SIZE      (*(u32*)0x80003100)
#define OS_SIM_MEM1_SIZE       (*(u32*)0x80003104)
#define OS_PHYS_MEM2_SIZE      (*(u32*)0x80003118)
#define OS_SIM_MEM2_SIZE       (*(u32*)0x8000311C)
#define OS_MEM2_TOP            (*(u32*)0x80003120)

typedef void (*OSErrorHandler)(u16 error, void* context, ...);
typedef BOOL (*OSShutdownFunction)(BOOL final, u32 event);

typedef struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    struct OSShutdownFunctionInfo* next;
    struct OSShutdownFunctionInfo* prev;
} OSShutdownFunctionInfo;

#define __MEMRegs ((volatile u16*)0xCC004000)

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void __OSMaskInterrupts(u32 mask);
extern void __OSUnmaskInterrupts(u32 mask);
extern void __OSSetInterruptHandler(s16 interrupt, void* handler);
extern void __OSUnhandledException(u8 exception, void* context, u32 dsisr, u32 dar);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo* info);
extern void DCInvalidateRange(void* addr, u32 nBytes);

extern OSErrorHandler __OSErrorTable[17];

static BOOL OnShutdown(BOOL final, u32 event);
static OSShutdownFunctionInfo ShutdownFunctionInfo = { OnShutdown, 127 };

u32 OSGetPhysicalMem2Size(void) {
    return *(u32*)0x80003118;
}

u32 OSGetConsoleSimulatedMem1Size(void) {
    return *(u32*)0x80003104;
}

u32 OSGetConsoleSimulatedMem2Size(void) {
    return *(u32*)0x8000311C;
}

static BOOL OnShutdown(BOOL final, u32 event) {
    if (final) {
        __MEMRegs[8] = 0xFF;
        __OSMaskInterrupts(0xF0000000);
    }
    return TRUE;
}

static void MEMIntrruptHandler(s16 interrupt, void* context) {
    u32 addr;
    u32 cause;

    cause = __MEMRegs[15];
    addr = (((u32)__MEMRegs[18] & 0x3FF) << 16) | __MEMRegs[17];
    __MEMRegs[16] = 0;

    if (__OSErrorTable[15] != NULL) {
        __OSErrorTable[15](15, context, cause, addr);
        return;
    }

    __OSUnhandledException(15, context, cause, addr);
}

static asm void Config24MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x0000
    addi r4, r4, 0x0002
    lis r3, 0x8000
    addi r3, r3, 0x01FF
    lis r6, 0x0100
    addi r6, r6, 0x0002
    lis r5, 0x8100
    addi r5, r5, 0x00FF
    isync
    mtspr DBAT0U, r7
    mtspr DBAT0L, r4
    mtspr DBAT0U, r3
    isync
    mtspr IBAT0U, r7
    mtspr IBAT0L, r4
    mtspr IBAT0U, r3
    isync
    mtspr DBAT2U, r7
    mtspr DBAT2L, r6
    mtspr DBAT2U, r5
    isync
    mtspr IBAT2U, r7
    mtspr IBAT2L, r6
    mtspr IBAT2U, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtspr SRR1, r3
    mflr r3
    mtspr SRR0, r3
    rfi
}

static asm void Config48MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 0x0002
    lis r3, 0x9000
    addi r3, r3, 0x03FF
    lis r6, 0x1000
    addi r6, r6, 0x002A
    lis r5, 0xD000
    addi r5, r5, 0x07FF
    isync
    mtspr 0x238, r7
    mtspr 0x239, r4
    mtspr 0x238, r3
    isync
    mtspr 0x230, r7
    mtspr 0x231, r7
    isync
    mtspr 0x23A, r7
    mtspr 0x23B, r6
    mtspr 0x23A, r5
    isync
    mtspr 0x232, r7
    mtspr 0x233, r7
    isync
    lis r4, 0x1200
    addi r4, r4, 0x0002
    lis r3, 0x9200
    addi r3, r3, 0x01FF
    lis r6, 0x1300
    addi r6, r6, 0x0002
    lis r5, 0x9300
    addi r5, r5, 0x007F
    isync
    mtspr 0x23C, r7
    mtspr 0x23D, r4
    mtspr 0x23C, r3
    isync
    mtspr 0x234, r7
    mtspr 0x235, r7
    isync
    mtspr 0x23E, r7
    mtspr 0x23F, r6
    mtspr 0x23E, r5
    isync
    mtspr 0x236, r7
    mtspr 0x237, r7
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtspr SRR1, r3
    mflr r3
    mtspr SRR0, r3
    rfi
}

static asm void Config56MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 0x0002
    lis r3, 0x9000
    addi r3, r3, 0x03FF
    lis r6, 0x1000
    addi r6, r6, 0x002A
    lis r5, 0xD000
    addi r5, r5, 0x07FF
    isync
    mtspr 0x238, r7
    mtspr 0x239, r4
    mtspr 0x238, r3
    isync
    mtspr 0x230, r7
    mtspr 0x231, r7
    isync
    mtspr 0x23A, r7
    mtspr 0x23B, r6
    mtspr 0x23A, r5
    isync
    mtspr 0x232, r7
    mtspr 0x233, r7
    isync
    lis r4, 0x1200
    addi r4, r4, 0x0002
    lis r3, 0x9200
    addi r3, r3, 0x01FF
    lis r6, 0x1300
    addi r6, r6, 0x0002
    lis r5, 0x9300
    addi r5, r5, 0x00FF
    isync
    mtspr 0x23C, r7
    mtspr 0x23D, r4
    mtspr 0x23C, r3
    isync
    mtspr 0x234, r7
    mtspr 0x235, r7
    isync
    mtspr 0x23E, r7
    mtspr 0x23F, r6
    mtspr 0x23E, r5
    isync
    mtspr 0x236, r7
    mtspr 0x237, r7
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtspr SRR1, r3
    mflr r3
    mtspr SRR0, r3
    rfi
}

static asm void Config64MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 0x0002
    lis r3, 0x9000
    addi r3, r3, 0x07FF
    lis r6, 0x1000
    addi r6, r6, 0x002A
    lis r5, 0xD000
    addi r5, r5, 0x07FF
    isync
    mtspr 0x238, r7
    mtspr 0x239, r4
    mtspr 0x238, r3
    isync
    mtspr 0x230, r7
    mtspr 0x231, r7
    isync
    mtspr 0x23A, r7
    mtspr 0x23B, r6
    mtspr 0x23A, r5
    isync
    mtspr 0x232, r7
    mtspr 0x233, r7
    isync
    mtspr 0x234, r7
    mtspr 0x235, r7
    isync
    mtspr 0x236, r7
    mtspr 0x237, r7
    isync
    mtspr 0x23C, r7
    mtspr 0x23D, r7
    isync
    mtspr 0x23E, r7
    mtspr 0x23F, r7
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtspr SRR1, r3
    mflr r3
    mtspr SRR0, r3
    rfi
}

static asm void Config112MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 0x0002
    lis r3, 0x9000
    addi r3, r3, 0x07FF
    lis r6, 0x1000
    addi r6, r6, 0x002A
    lis r5, 0xD000
    addi r5, r5, 0x0FFF
    isync
    mtspr 0x238, r7
    mtspr 0x239, r4
    mtspr 0x238, r3
    isync
    mtspr 0x230, r7
    mtspr 0x231, r7
    isync
    mtspr 0x23A, r7
    mtspr 0x23B, r6
    mtspr 0x23A, r5
    isync
    mtspr 0x232, r7
    mtspr 0x233, r7
    isync
    lis r4, 0x1400
    addi r4, r4, 0x0002
    lis r3, 0x9400
    addi r3, r3, 0x03FF
    lis r6, 0x1600
    addi r6, r6, 0x0002
    lis r5, 0x9600
    addi r5, r5, 0x01FF
    isync
    mtspr 0x23C, r7
    mtspr 0x23D, r4
    mtspr 0x23C, r3
    isync
    mtspr 0x234, r7
    mtspr 0x235, r7
    isync
    mtspr 0x23E, r7
    mtspr 0x23F, r6
    mtspr 0x23E, r5
    isync
    mtspr 0x236, r7
    mtspr 0x237, r7
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtspr SRR1, r3
    mflr r3
    mtspr SRR0, r3
    rfi
}

static asm void Config128MB(void) {
    nofralloc
    li r7, 0
    lis r4, 0x1000
    addi r4, r4, 0x0002
    lis r3, 0x9000
    addi r3, r3, 0x0FFF
    lis r6, 0x1000
    addi r6, r6, 0x002A
    lis r5, 0xD000
    addi r5, r5, 0x0FFF
    isync
    mtspr 0x238, r7
    mtspr 0x239, r4
    mtspr 0x238, r3
    isync
    mtspr 0x230, r7
    mtspr 0x231, r7
    isync
    mtspr 0x23A, r7
    mtspr 0x23B, r6
    mtspr 0x23A, r5
    isync
    mtspr 0x232, r7
    mtspr 0x233, r7
    isync
    mtspr 0x234, r7
    mtspr 0x235, r7
    isync
    mtspr 0x236, r7
    mtspr 0x237, r7
    isync
    mtspr 0x23C, r7
    mtspr 0x23D, r7
    isync
    mtspr 0x23E, r7
    mtspr 0x23F, r7
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtspr SRR1, r3
    mflr r3
    mtspr SRR0, r3
    rfi
}

static asm void RealMode(register u32 addr) {
    nofralloc
    clrlwi addr, addr, 2
    mtspr SRR0, addr
    mfmsr r3
    rlwinm r3, r3, 0, 28, 25
    mtspr SRR1, r3
    rfi
}

static void BATConfig(u32 param) {
    u32 simMem1 = *(u32*)0x80003104;
    u32 physMem1 = *(u32*)0x80003100;
    u32 simMem2;
    u32 mem2Top;

    if (simMem1 < physMem1 && simMem1 == 0x01800000) {
        DCInvalidateRange((void*)0x81800000, 0x01800000);
        __MEMRegs[20] = 2;
    }

    if (simMem1 <= 0x01800000) {
        RealMode((u32)Config24MB);
    }

    simMem2 = *(u32*)0x8000311C;
    mem2Top = *(u32*)0x80003120;

    if (simMem2 <= 0x04000000) {
        if (mem2Top <= 0x93400000) {
            RealMode((u32)Config48MB);
        } else if (mem2Top <= 0x93800000) {
            RealMode((u32)Config56MB);
        } else {
            RealMode((u32)Config64MB);
        }
    } else if (simMem2 <= 0x08000000) {
        if (mem2Top <= 0x97000000) {
            RealMode((u32)Config112MB);
        } else {
            RealMode((u32)Config128MB);
        }
    }

    while (param != 0x000BA2CF) {
    }
}

void Config24MBWrapper(u32 param) {
    RealMode((u32)Config24MB);
    while (param != 0x000BA2CF) {
    }
}

void __OSInitMemoryProtection(void) {
    static BOOL Initialized = FALSE;
    u32 padding[8];
    BOOL enabled;
    if (Initialized) {
        return;
    }

    enabled = OSDisableInterrupts();
        __MEMRegs[16] = 0;
        __MEMRegs[8] = 0xFF;
        __OSMaskInterrupts(0xF0000000);

        __OSSetInterruptHandler(0, MEMIntrruptHandler);
        __OSSetInterruptHandler(1, MEMIntrruptHandler);
        __OSSetInterruptHandler(2, MEMIntrruptHandler);
        __OSSetInterruptHandler(3, MEMIntrruptHandler);
        __OSSetInterruptHandler(4, MEMIntrruptHandler);

        OSRegisterShutdownFunction(&ShutdownFunctionInfo);

        BATConfig(0x000BA2CF);

        __OSUnmaskInterrupts(0x08000000);
        Initialized = TRUE;
        OSRestoreInterrupts(enabled);
}
