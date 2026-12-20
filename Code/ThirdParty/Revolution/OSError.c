typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned long long u64;
typedef double f64;
typedef int BOOL;

#define NULL ((void*)0)

typedef u8 __OSException;
typedef u16 OSError;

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

typedef struct OSThread {
    OSContext context;
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    void* val;
    void* queue;
    struct OSThread* next;
    struct OSThread* prev;
    void* mutexQueue[2];
    void* mutex;
    void* ownedMutexQueue[2];
    struct OSThread* nextActive;
    struct OSThread* prevActive;
    u32* stackBase;
    u32* stackEnd;
} OSThread;

typedef void (*OSErrorHandler)(OSError error, OSContext* context, ...);

typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
} va_list[1];

#define OS_ERROR_FPE 16
#define OS_CONTEXT_STATE_FPUSAVED 0x0001
#define MSR_FE0 0x00000800
#define MSR_FE1 0x00000100
#define MSR_FP  0x00002000
#define MSR_RI  0x00000002

#define FPSCR_ENABLE  0x000000F8
#define FPSCR_ALL     0x6005F8FF
#define FPSCR_NI      0x00000004

#define __OSFPUContext (*(OSContext**)0x800000D8)
#define __OSActiveThreadQueue_head (*(OSThread**)0x800000DC)

extern u32 __OSLastInterruptSrr0;
extern s16 __OSLastInterrupt;
extern s64 __OSLastInterruptTime;

OSErrorHandler __OSErrorTable[17];
u32 __OSFpscrEnableBits = 0x000000F8;

extern void OSReport(const char* msg, ...);
extern void OSReport_va(const char* msg, va_list list); /* fn_80017480 = OSReportV? / vprintf */
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern u32 OSGetStackPointer(void);
extern void PPCHalt(void);
extern u32 PPCMfmsr(void);
extern void PPCMtmsr(u32 val);
extern u32 PPCMffpscr(void);
extern void PPCMtfpscr(u32 val);
extern s64 OSGetTime(void);
extern void OSSaveFPUContext(OSContext* context);
extern void OSLoadContext(OSContext* context);
extern void OSDumpContext(OSContext* context);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void __OSReschedule(void);

extern void fn_80017480(const char* msg, va_list list);

void OSPanic(const char* file, int line, const char* msg, ...) {
    va_list marker;
    u32 i;
    u32* p;

    OSDisableInterrupts();
    __builtin_va_info(&marker);
    fn_80017480(msg, marker);
    OSReport(" in \"%s\" on line %d.\n", file, line);

    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, p = (u32*)OSGetStackPointer();
         p != NULL && (u32)p != 0xFFFFFFFF && i++ < 16;
         p = (u32*)*p) {
        OSReport("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
    }
    PPCHalt();
}

OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler) {
    OSErrorHandler oldHandler;
    BOOL enabled = OSDisableInterrupts();

    oldHandler = __OSErrorTable[error];
    __OSErrorTable[error] = handler;

    if (error == OS_ERROR_FPE) {
        u32 msr;
        u32 fpscr;
        OSThread* thread;

        msr = PPCMfmsr();
        PPCMtmsr(msr | MSR_FP);
        fpscr = PPCMffpscr();

        if (handler != NULL) {
            for (thread = __OSActiveThreadQueue_head; thread != NULL; thread = thread->nextActive) {
                thread->context.srr1 |= (MSR_FE0 | MSR_FE1);
                if (!(thread->context.state & OS_CONTEXT_STATE_FPUSAVED)) {
                    int i;
                    thread->context.state |= OS_CONTEXT_STATE_FPUSAVED;
                    for (i = 0; i < 32; i++) {
                        *(u64*)&thread->context.fpr[i] = 0xFFFFFFFFFFFFFFFFULL;
                        *(u64*)&thread->context.psf[i] = 0xFFFFFFFFFFFFFFFFULL;
                    }
                    thread->context.fpscr = FPSCR_NI;
                }
                thread->context.fpscr |= (__OSFpscrEnableBits & FPSCR_ENABLE);
                thread->context.fpscr &= FPSCR_ALL;
            }
            fpscr |= (__OSFpscrEnableBits & FPSCR_ENABLE);
            msr |= (MSR_FE0 | MSR_FE1);
        } else {
            for (thread = __OSActiveThreadQueue_head; thread != NULL; thread = thread->nextActive) {
                thread->context.srr1 &= ~(MSR_FE0 | MSR_FE1);
                thread->context.fpscr &= ~FPSCR_ENABLE;
                thread->context.fpscr &= FPSCR_ALL;
            }
            fpscr &= ~FPSCR_ENABLE;
            msr &= ~(MSR_FE0 | MSR_FE1);
        }

        fpscr &= FPSCR_ALL;
        PPCMtfpscr(fpscr);
        PPCMtmsr(msr);
    }

    OSRestoreInterrupts(enabled);
    return oldHandler;
}

void __OSUnhandledException(__OSException exception, OSContext* context, u32 dsisr, u32 dar) {
    s64 now = OSGetTime();

    if (!(context->srr1 & MSR_RI)) {
        OSReport("Non-recoverable Exception %d", exception);
    } else {
        if (exception == 6 && (context->srr1 & 0x00100000) && __OSErrorTable[OS_ERROR_FPE] != NULL) {
            u32 fpscr;
            u32 msr;

            exception = OS_ERROR_FPE;
            msr = PPCMfmsr();
            PPCMtmsr(msr | MSR_FP);
            if (__OSFPUContext != NULL) {
                OSSaveFPUContext(__OSFPUContext);
            }
            fpscr = PPCMffpscr();
            PPCMtfpscr(fpscr & FPSCR_ALL);
            PPCMtmsr(msr);

            if (__OSFPUContext == context) {
                OSDisableScheduler();
                __OSErrorTable[OS_ERROR_FPE](OS_ERROR_FPE, context, dsisr, dar);
                context->srr1 &= ~MSR_FP;
                __OSFPUContext = NULL;
                context->fpscr &= FPSCR_ALL;
                OSEnableScheduler();
                __OSReschedule();
            } else {
                context->srr1 &= ~MSR_FP;
                __OSFPUContext = NULL;
            }
            OSLoadContext(context);
        }

        if (__OSErrorTable[exception] != NULL) {
            OSDisableScheduler();
            __OSErrorTable[exception](exception, context, dsisr, dar);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }

        if (exception == 8) {
            OSLoadContext(context);
        }

        OSReport("Unhandled Exception %d", exception);
    }

    OSReport("\n");
    OSDumpContext(context);
    OSReport("\nDSISR = 0x%08x                   DAR  = 0x%08x\n", dsisr, dar);
    OSReport("TB = 0x%016llx\n", now);

    switch (exception) {
    case 2:
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access invalid address 0x%x (read from DAR)\n",
                 context->srr0, dar);
        break;
    case 3:
        OSReport("\nAttempted to fetch instruction from invalid address 0x%x (read from SRR0)\n",
                 context->srr0);
        break;
    case 5:
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access unaligned address 0x%x (read from DAR)\n",
                 context->srr0, dar);
        break;
    case 6:
        OSReport("\nProgram exception : Possible illegal instruction/operation at or around 0x%x (read from SRR0)\n",
                 context->srr0, dar);
        break;
    case 15:
        OSReport("\n");
        OSReport("AI DMA Address =   0x%04x%04x\n",
                 *(volatile u16*)0xCC005030, *(volatile u16*)0xCC005032);
        OSReport("ARAM DMA Address = 0x%04x%04x\n",
                 *(volatile u16*)0xCC005020, *(volatile u16*)0xCC005022);
        OSReport("DI DMA Address =   0x%08x\n",
                 *(volatile u32*)0xCD006014);
        break;
    }

    OSReport("\nLast interrupt (%d): SRR0 = 0x%08x  TB = 0x%016llx\n",
             __OSLastInterrupt, __OSLastInterruptSrr0, __OSLastInterruptTime);
    PPCHalt();
}
