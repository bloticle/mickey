#define NULL 0

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef int BOOL;
typedef signed long long OSTime;
typedef s32 __OSInterrupt;
typedef void (*AIDCallback)(void);
typedef struct OSContext {
    u8 _pad[0x2C8];
} OSContext;
typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, OSContext* context);

#define __AI_REG_BASE  ((volatile u32*)0xCD006C00)
#define __DSP_REG_BASE ((volatile u16*)0xCC005000)
extern u32 __OSBusClock : 0x800000F8;
#define __OS_BUS_CLOCK __OSBusClock

#define AI_CONTROL     0
#define AI_VOLUME      1
#define AI_SAMPLE_CNT  2
#define AI_IT          3

#define DSP_CONTROL_STATUS 5
#define DSP_AR_SIZE        9
#define DSP_DMA_START_HI   24
#define DSP_DMA_START_LO   25
#define DSP_DMA_CTRL_LEN   27
#define DSP_DMA_LEFT       29

#define FALSE 0
#define TRUE  1

#define __OS_INTERRUPT_DSP_AI 5
#define OS_INTERRUPTMASK_DSP_AI 0x04000000

const char* __AIVersion = "<< RVL_SDK - AI \trelease build: Dec 11 2009 15:55:41 (0x4302_145) >>";

extern void OSRegisterVersion(const char* version);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern __OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern OSTime OSGetTime(void);

extern u32 __OS_OldStack; /* 0x8070D7B0 */
extern u32 __OS_NewStack; /* 0x8070D7B4 */

static AIDCallback __AID_Callback;
static u8* __CallbackStack;
static u8* __OldStack;
static OSTime bound_32KHz;
static OSTime bound_48KHz;
static OSTime min_wait;
static OSTime max_wait;
static OSTime buffer;
static BOOL __AID_Active;
static BOOL __AI_init_flag;

static void __AIDHandler(__OSInterrupt interrupt, OSContext* context);
static asm void __AICallbackStackSwitch(register void* cb);
static void __AI_SRC_INIT(void);

static inline u32 __OSMillisecondsToTicks(u32 msec) {
    return msec * ((__OS_BUS_CLOCK / 4) / 1000);
}

static inline u32 __OSMicrosecondsToTicks(u32 usec) {
    return usec * ((__OS_BUS_CLOCK / 4) / 125000) / 8000;
}

AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    AIDCallback old = __AID_Callback;
    BOOL enabled = OSDisableInterrupts();
    __AID_Callback = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

void AIInitDMA(u32 start_addr, u32 length) {
    BOOL enabled = OSDisableInterrupts();

    __DSP_REG_BASE[DSP_DMA_START_HI] = (u16)((__DSP_REG_BASE[DSP_DMA_START_HI] & ~0x1FFF) | (start_addr >> 16));
    __DSP_REG_BASE[DSP_DMA_START_LO] = (u16)((__DSP_REG_BASE[DSP_DMA_START_LO] & ~0xFFE0) | (start_addr & 0xFFFF));
    __DSP_REG_BASE[DSP_DMA_CTRL_LEN] = (u16)((__DSP_REG_BASE[DSP_DMA_CTRL_LEN] & ~0x7FFF) | ((length >> 5) & 0xFFFF));

    OSRestoreInterrupts(enabled);
}

void AIStartDMA(void) {
    __DSP_REG_BASE[DSP_DMA_CTRL_LEN] |= 0x8000;
}

void AIStopDMA(void) {
    __DSP_REG_BASE[DSP_DMA_CTRL_LEN] &= ~0x8000;
}

u32 AIGetDMABytesLeft(void) {
    return (u32)(__DSP_REG_BASE[DSP_DMA_LEFT] & 0x7FFF) << 5;
}

u32 AIGetDMAStartAddr(void) {
    return (((u32)__DSP_REG_BASE[DSP_DMA_START_HI] & 0x1FFF) << 16) |
           ((u32)__DSP_REG_BASE[DSP_DMA_START_LO] & 0xFFE0);
}

u32 AIGetDMALength(void) {
    return (u32)(__DSP_REG_BASE[DSP_DMA_CTRL_LEN] & 0x7FFF) << 5;
}

BOOL AICheckInit(void) {
    return __AI_init_flag;
}

void AIInit(u8* stack) {
    if (__AI_init_flag == TRUE) {
        return;
    }

    OSRegisterVersion(__AIVersion);

    bound_32KHz = (OSTime)__OSMicrosecondsToTicks(31524);
    bound_48KHz = (OSTime)__OSMicrosecondsToTicks(42024);
    min_wait = (OSTime)__OSMicrosecondsToTicks(42000);
    max_wait = (OSTime)__OSMicrosecondsToTicks(63000);
    buffer = (OSTime)__OSMicrosecondsToTicks(3000);

    __AI_REG_BASE[AI_CONTROL] &= ~0x15;
    __AI_REG_BASE[AI_VOLUME] = 0;
    __AI_REG_BASE[AI_IT] = 0;

    __AI_REG_BASE[AI_CONTROL] = (__AI_REG_BASE[AI_CONTROL] & ~0x20) | 0x20;
    if (((__AI_REG_BASE[AI_CONTROL] & 0x40) >> 6) ^ 1) {
        BOOL enabled;
        __AI_REG_BASE[AI_CONTROL] &= ~0x40;
        enabled = OSDisableInterrupts();
        __AI_SRC_INIT();
        __AI_REG_BASE[AI_CONTROL] |= 0x40;
        OSRestoreInterrupts(enabled);
    }

    __AID_Callback = NULL;
    __CallbackStack = stack;
    __OSSetInterruptHandler(__OS_INTERRUPT_DSP_AI, __AIDHandler);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_DSP_AI);
    __AI_init_flag = TRUE;
}

void AIReset(void) {
    __AI_init_flag = FALSE;
}

static void __AIDHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;
    u16 tmp;

    tmp = __DSP_REG_BASE[DSP_CONTROL_STATUS];
    tmp = (u16)((tmp & ~0x00A0) | 0x0008);
    __DSP_REG_BASE[DSP_CONTROL_STATUS] = tmp;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (__AID_Callback && !__AID_Active) {
        __AID_Active = TRUE;
        if (__CallbackStack) {
            __AICallbackStackSwitch(__AID_Callback);
        } else {
            __AID_Callback();
        }
        __AID_Active = FALSE;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

static asm void __AICallbackStackSwitch(register void* cb) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r1
    mr r31, r3
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    stw r1, 0x0(r5)
    lis r5, __CallbackStack@ha
    addi r5, r5, __CallbackStack@l
    lwz r1, 0x0(r5)
    subi r1, r1, 8
    mtlr r31
    blrl
    lis r5, __OldStack@ha
    addi r5, r5, __OldStack@l
    lwz r1, 0x0(r5)
    mr r10, r1
    lwz r31, 0xc(r10)
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    mr r1, r10
    mtlr r0
    blr
}

static void __AI_SRC_INIT(void) {
    OSTime rising_32khz = 0;
    OSTime rising_48khz = 0;
    OSTime diff = 0;
    OSTime t1 = 0;
    u32 temp0;
    u32 temp1;
    u32 done = 0;
    u32 volume = 0;
    u32 InitCnt = 0;
    u32 walking = 0;
    OSTime temp = 0;

    while (!done) {
        __AI_REG_BASE[AI_CONTROL] = (__AI_REG_BASE[AI_CONTROL] & ~0x20) | 0x20;
        __AI_REG_BASE[AI_CONTROL] &= ~0x02;
        __AI_REG_BASE[AI_CONTROL] = (__AI_REG_BASE[AI_CONTROL] & ~0x01) | 0x01;

        temp0 = __AI_REG_BASE[AI_SAMPLE_CNT] & ~0x80000000;
        while (temp0 == (__AI_REG_BASE[AI_SAMPLE_CNT] & ~0x80000000)) {
        }
        rising_32khz = OSGetTime();

        __AI_REG_BASE[AI_CONTROL] = (__AI_REG_BASE[AI_CONTROL] & ~0x02) | 0x02;
        __AI_REG_BASE[AI_CONTROL] = (__AI_REG_BASE[AI_CONTROL] & ~0x01) | 0x01;

        temp1 = __AI_REG_BASE[AI_SAMPLE_CNT] & ~0x80000000;
        while (temp1 == (__AI_REG_BASE[AI_SAMPLE_CNT] & ~0x80000000)) {
        }
        rising_48khz = OSGetTime();

        diff = rising_48khz - rising_32khz;
        __AI_REG_BASE[AI_CONTROL] &= ~0x02;
        __AI_REG_BASE[AI_CONTROL] &= ~0x01;

        if (diff < bound_32KHz - buffer) {
            temp = min_wait;
            done = 1;
            InitCnt++;
        } else if (diff >= bound_32KHz + buffer && diff < bound_48KHz - buffer) {
            temp = max_wait;
            done = 1;
            InitCnt++;
        } else {
            done = 0;
            walking = 1;
            InitCnt++;
        }
    }

    t1 = rising_48khz + temp;
    while (OSGetTime() < t1) {
    }
}
