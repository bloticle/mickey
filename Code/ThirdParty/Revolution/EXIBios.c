typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef int s32;
typedef int BOOL;

typedef void (*EXICallback)(s32 chan, void* context);
typedef void (*__OSInterruptHandler)(s16 interrupt, void* context);

typedef struct OSContext {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    double fpr[32];
    u32 fpscr_pad;
    u32 fpscr;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    u32 psf_pad;
    double psf[32];
} OSContext;

#define EXI_MAX_CHAN 3
#define EXI_MAX_DEV  3
#define EXI_MAX_FREQ 6

#define EXI_STATE_DMA      0x01
#define EXI_STATE_IMM      0x02
#define EXI_STATE_SELECTED 0x04
#define EXI_STATE_ATTACHED 0x08
#define EXI_STATE_LOCKED   0x10
#define EXI_STATE_BUSY     (EXI_STATE_DMA | EXI_STATE_IMM)

#define EXI_REG_MAX 5
#define EXI_0CR_TSTART_MASK  0x00000001
#define EXI_0CR_DMA_MASK     0x00000002
#define EXI_0CR_RW_SHIFT     2
#define EXI_0CR_TLEN_SHIFT   4

#define EXI_0CSR_EXIINTMASK  0x00000001
#define EXI_0CSR_EXIINT      0x00000002
#define EXI_0CSR_TCINTMASK   0x00000004
#define EXI_0CSR_TCINT       0x00000008
#define EXI_0CSR_EXTINTMASK  0x00000400
#define EXI_0CSR_EXTINT      0x00000800
#define EXI_0CSR_EXT         0x00001000
#define EXI_0CSR_ROMDIS      0x00002000

#define EXI_0CSR_CLEAR_MASK  0x000007F5
#define EXI_0CSR_CS_MASK     0x00000405

#define OS_INTERRUPTMASK_EXI_0_EXI (0x80000000u >> 9)
#define OS_INTERRUPTMASK_EXI_0_TC  (0x80000000u >> 10)
#define OS_INTERRUPTMASK_EXI_0_EXT (0x80000000u >> 11)
#define OS_INTERRUPTMASK_EXI_1_EXI (0x80000000u >> 12)
#define OS_INTERRUPTMASK_EXI_1_TC  (0x80000000u >> 13)
#define OS_INTERRUPTMASK_EXI_1_EXT (0x80000000u >> 14)
#define OS_INTERRUPTMASK_EXI_2_EXI (0x80000000u >> 15)
#define OS_INTERRUPTMASK_EXI_2_TC  (0x80000000u >> 16)
#define OS_INTERRUPTMASK_PI_DEBUG  (0x80000000u >> 25)
#define OS_INTERRUPTMASK_EXI_0     (OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_0_TC | OS_INTERRUPTMASK_EXI_0_EXT)
#define OS_INTERRUPTMASK_EXI_1     (OS_INTERRUPTMASK_EXI_1_EXI | OS_INTERRUPTMASK_EXI_1_TC | OS_INTERRUPTMASK_EXI_1_EXT)
#define OS_INTERRUPTMASK_EXI_2     (OS_INTERRUPTMASK_EXI_2_EXI | OS_INTERRUPTMASK_EXI_2_TC)
#define OS_INTERRUPTMASK_EXI       (OS_INTERRUPTMASK_EXI_0 | OS_INTERRUPTMASK_EXI_1 | OS_INTERRUPTMASK_EXI_2)

#define __OS_INTERRUPT_EXI_0_EXI 9
#define __OS_INTERRUPT_EXI_0_TC  10
#define __OS_INTERRUPT_EXI_0_EXT 11
#define __OS_INTERRUPT_EXI_1_EXI 12
#define __OS_INTERRUPT_EXI_1_TC  13
#define __OS_INTERRUPT_EXI_1_EXT 14
#define __OS_INTERRUPT_EXI_2_EXI 15
#define __OS_INTERRUPT_EXI_2_TC  16
#define __OS_INTERRUPT_PI_DEBUG  25

extern u32 __OSBusClock : 0x800000F8;
#define OS_BUS_CLOCK         __OSBusClock
#define OS_CONSOLE_NDEV2_0   0x00000000
#define OS_CONSOLE_RETAIL    0x00000000
#define OS_CONSOLE_MASK      0xF0000000
#define OS_CONSOLE_DEVKIT    0x10000000

extern u16 __OSBI2SimMem : 0x800030E6;
#define OS_BI2_SIM_MEM       __OSBI2SimMem
extern s32 __OSExiWait[2] : 0x800030C0;

#define EXI_READ_ID_CODE_MASK 0xFFFF0000
#define EXI_MEMCARD_ID        0x00000000

extern volatile u32 __EXIRegs[3][5] : 0xCD006800;

typedef struct EXIControl {
    EXICallback exiCallback; // 0x00
    EXICallback tcCallback;  // 0x04
    EXICallback extCallback; // 0x08
    volatile u32 state;      // 0x0C
    s32 immLen;              // 0x10
    u8* immBuf;              // 0x14
    u32 dev;                 // 0x18
    u32 id;                  // 0x1C
    s32 idTime;              // 0x20
    s32 items;               // 0x24
    struct {
        u32 dev;
        EXICallback callback;
    } queue[EXI_MAX_DEV];    // 0x28..0x40
} EXIControl;

static EXIControl Ecb[EXI_MAX_CHAN];
static u32 IDSerialPort1;

const char* __EXIVersion = "<< RVL_SDK - EXI \trelease build: Dec 11 2009 15:55:59 (0x4302_145) >>";

extern BOOL __OSInIPL;
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void __OSMaskInterrupts(u32 mask);
extern void __OSUnmaskInterrupts(u32 mask);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern __OSInterruptHandler __OSGetInterruptHandler(s16 interrupt);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern s64 OSGetTime(void);
extern u32 OSGetConsoleType(void);
extern u32 OSGetAppType(void);
extern void OSRegisterVersion(const char* version);
extern void __OSEnableBarnacle(s32 chan, u32 dev);
extern void* memmove(void* dst, const void* src, u32 n);

static BOOL __EXIProbe(s32 chan);
BOOL EXIGetID(s32 chan, u32 dev, u32* id);

static void SetExiInterruptMask(s32 chan, EXIControl* exi) {
    EXIControl* exi2 = &Ecb[2];

    switch (chan) {
    case 0:
        if ((exi->exiCallback == 0 && exi2->exiCallback == 0) || (exi->state & EXI_STATE_LOCKED)) {
            __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_2_EXI);
        } else {
            __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXI | OS_INTERRUPTMASK_EXI_2_EXI);
        }
        break;
    case 1:
        if (exi->exiCallback == 0 || (exi->state & EXI_STATE_LOCKED)) {
            __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXI);
        } else {
            __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXI);
        }
        break;
    case 2:
        if (__OSGetInterruptHandler(__OS_INTERRUPT_PI_DEBUG) == 0 || (exi->state & EXI_STATE_LOCKED)) {
            __OSMaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
        } else {
            __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_DEBUG);
        }
        break;
    }
}

static inline void CompleteTransfer(s32 chan) {
    EXIControl* exi = &Ecb[chan];
    s32 len;
    u8* buf;
    u32 data;
    s32 i;

    if (exi->state & EXI_STATE_BUSY) {
        if ((exi->state & EXI_STATE_IMM) && (len = exi->immLen) != 0) {
            buf = exi->immBuf;
            data = __EXIRegs[chan][4];
            for (i = 0; i < len; i++) {
                *buf++ = (u8)((data >> ((3 - i) * 8)) & 0xFF);
            }
        }
        exi->state &= ~EXI_STATE_BUSY;
    }
}

BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled = OSDisableInterrupts();

    if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->tcCallback = callback;
    if (exi->tcCallback) {
        u32 reg = __EXIRegs[chan][0];
        reg &= EXI_0CSR_CLEAR_MASK;
        reg |= EXI_0CSR_TCINT;
        __EXIRegs[chan][0] = reg;
        __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_TC >> (chan * 3));
    }

    exi->state |= EXI_STATE_IMM;

    if (type != 0) {
        u32 data = 0;
        s32 i;
        for (i = 0; i < len; i++) {
            data |= ((u8*)buf)[i] << ((3 - i) * 8);
        }
        __EXIRegs[chan][4] = data;
    }

    exi->immBuf = (u8*)buf;
    exi->immLen = (type != 1) ? len : 0;

    __EXIRegs[chan][3] = 1 | (type << EXI_0CR_RW_SHIFT) | ((len - 1) << EXI_0CR_TLEN_SHIFT);

    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL EXIImmEx(s32 chan, void* buf, s32 len, u32 type) {
    s32 xLen;

    while (len) {
        xLen = (len < 4) ? len : 4;
        if (!EXIImm(chan, buf, xLen, type, 0)) {
            return 0;
        }
        if (!EXISync(chan)) {
            return 0;
        }
        buf = (u8*)buf + xLen;
        len -= xLen;
    }
    return 1;
}

BOOL EXIDma(s32 chan, void* buf, s32 len, u32 type, EXICallback callback) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled = OSDisableInterrupts();

    if ((exi->state & EXI_STATE_BUSY) || !(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->tcCallback = callback;
    if (exi->tcCallback) {
        u32 reg = __EXIRegs[chan][0];
        reg &= EXI_0CSR_CLEAR_MASK;
        reg |= EXI_0CSR_TCINT;
        __EXIRegs[chan][0] = reg;
        __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_TC >> (chan * 3));
    }

    exi->state |= EXI_STATE_DMA;

    __EXIRegs[chan][1] = (u32)buf & ~0x1F;
    __EXIRegs[chan][2] = (u32)len;
    __EXIRegs[chan][3] = (type << EXI_0CR_RW_SHIFT) | EXI_0CR_DMA_MASK | EXI_0CR_TSTART_MASK;

    OSRestoreInterrupts(enabled);
    return 1;
}


BOOL EXISync(s32 chan) {
    EXIControl* exi = &Ecb[chan];
    BOOL rc = 0;
    BOOL enabled;

    while (exi->state & EXI_STATE_SELECTED) {
        if ((__EXIRegs[chan][3] & EXI_0CR_TSTART_MASK) == 0) {
            enabled = OSDisableInterrupts();
            if (exi->state & EXI_STATE_SELECTED) {
                CompleteTransfer(chan);
                if (OSGetAppType() != 0xFF ||
                    ((OSGetConsoleType() & 0xF0000000) == 0x20000000) ||
                    (exi->immLen != 4) ||
                    ((__EXIRegs[chan][0] & 0x00000070) != 0) ||
                    ((__EXIRegs[chan][4] != 0x01010000) && (__EXIRegs[chan][4] != 0x05070000) && (__EXIRegs[chan][4] != 0x04220001)) ||
                    (OS_BI2_SIM_MEM == 0x8200)) {
                    rc = 1;
                }
            }
            OSRestoreInterrupts(enabled);
            break;
        }
    }
    return rc;
}

EXICallback EXISetExiCallback(s32 chan, EXICallback exiCallback) {
    EXIControl* exi = &Ecb[chan];
    EXICallback prev;
    BOOL enabled = OSDisableInterrupts();

    prev = exi->exiCallback;
    exi->exiCallback = exiCallback;
    if (chan != 2) {
        SetExiInterruptMask(chan, exi);
    } else {
        SetExiInterruptMask(0, &Ecb[0]);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}

static BOOL __EXIProbe(s32 chan) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled;
    BOOL rc;
    u32 cpr;
    s32 t;

    if (chan == 2) {
        return 1;
    }

    rc = 1;
    enabled = OSDisableInterrupts();
    cpr = __EXIRegs[chan][0];

    if (!(exi->state & EXI_STATE_ATTACHED)) {
        if (cpr & EXI_0CSR_EXTINT) {
            u32 reg = __EXIRegs[chan][0];
            reg &= EXI_0CSR_CLEAR_MASK;
            reg |= EXI_0CSR_EXTINT;
            __EXIRegs[chan][0] = reg;
            exi->idTime = 0;
            __OSExiWait[chan] = 0;
        }

        if (cpr & EXI_0CSR_EXT) {
            t = (s32)((OSGetTime() / ((OS_BUS_CLOCK / 4) / 1000)) / 100) + 1;
            if (__OSExiWait[chan] == 0) {
                __OSExiWait[chan] = t;
            }
            if (t - (s32)__OSExiWait[chan] < 3) {
                rc = 0;
            }
        } else {
            exi->idTime = 0;
            __OSExiWait[chan] = 0;
            rc = 0;
        }
    } else if (!(cpr & EXI_0CSR_EXT) || (cpr & EXI_0CSR_EXTINT)) {
        exi->idTime = 0;
        __OSExiWait[chan] = 0;
        rc = 0;
    }

    OSRestoreInterrupts(enabled);
    return rc;
}

static inline BOOL __EXIAttach(s32 chan, EXICallback extCallback) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled = OSDisableInterrupts();
    BOOL rc;

    if ((exi->state & EXI_STATE_ATTACHED) || !__EXIProbe(chan)) {
        OSRestoreInterrupts(enabled);
        rc = 0;
    } else {
        u32 reg = __EXIRegs[chan][0];
        reg &= EXI_0CSR_CLEAR_MASK;
        reg |= EXI_0CSR_EXIINT;
        __EXIRegs[chan][0] = reg;
        exi->extCallback = extCallback;
        __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT >> (chan * 3));
        exi->state |= EXI_STATE_ATTACHED;
        OSRestoreInterrupts(enabled);
        rc = 1;
    }
    return rc;
}

BOOL EXIAttach(s32 chan, EXICallback extCallback) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled;
    BOOL rc;

    if (__EXIProbe(chan) && exi->idTime == 0) {
        u32 id;
        EXIGetID(chan, 0, &id);
    }

    enabled = OSDisableInterrupts();
    if (exi->idTime == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    rc = __EXIAttach(chan, extCallback);
    OSRestoreInterrupts(enabled);
    return rc;
}

BOOL EXIDetach(s32 chan) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled = OSDisableInterrupts();

    if (!(exi->state & EXI_STATE_ATTACHED)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }

    if ((exi->state & EXI_STATE_LOCKED) && exi->dev == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~EXI_STATE_ATTACHED;
    __OSMaskInterrupts((OS_INTERRUPTMASK_EXI_0_EXT | OS_INTERRUPTMASK_EXI_0_EXI) >> (chan * 3));
    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL EXISelect(s32 chan, u32 dev, u32 freq) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled = OSDisableInterrupts();
    u32 cpr;

    if ((exi->state & EXI_STATE_SELECTED) ||
        (chan != 2 && ((dev == 0 && !(exi->state & EXI_STATE_ATTACHED) && !__EXIProbe(chan)) ||
                       !(exi->state & EXI_STATE_LOCKED) || exi->dev != dev))) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state |= EXI_STATE_SELECTED;
    cpr = __EXIRegs[chan][0];
    cpr &= EXI_0CSR_CS_MASK;
    cpr |= ((1 << dev) << 7) | (freq << 4);
    __EXIRegs[chan][0] = cpr;

    if (exi->state & EXI_STATE_ATTACHED) {
        switch (chan) {
        case 0:
            __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT);
            break;
        case 1:
            __OSMaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXT);
            break;
        }
    }

    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL EXIDeselect(s32 chan) {
    EXIControl* exi = &Ecb[chan];
    u32 cpr;
    BOOL enabled = OSDisableInterrupts();

    if (!(exi->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~EXI_STATE_SELECTED;
    cpr = __EXIRegs[chan][0];
    __EXIRegs[chan][0] = cpr & EXI_0CSR_CS_MASK;

    if (exi->state & EXI_STATE_ATTACHED) {
        switch (chan) {
        case 0:
            __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_0_EXT);
            break;
        case 1:
            __OSUnmaskInterrupts(OS_INTERRUPTMASK_EXI_1_EXT);
            break;
        }
    }

    OSRestoreInterrupts(enabled);
    if (chan != 2 && (cpr & 0x80)) {
        return __EXIProbe(chan) ? 1 : 0;
    }
    return 1;
}

static void EXIIntrruptHandler(s16 interrupt, OSContext* context) {
    s32 chan = (interrupt - __OS_INTERRUPT_EXI_0_EXI) / 3;
    EXIControl* exi = &Ecb[chan];
    EXICallback callback;
    u32 reg;

    reg = __EXIRegs[chan][0];
    reg &= EXI_0CSR_CLEAR_MASK;
    reg |= EXI_0CSR_EXIINT;
    __EXIRegs[chan][0] = reg;

    callback = exi->exiCallback;
    if (callback) {
        OSContext exceptionContext;
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback(chan, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

static void TCIntrruptHandler(s16 interrupt, OSContext* context) {
    s32 chan = (interrupt - __OS_INTERRUPT_EXI_0_TC) / 3;
    EXIControl* exi = &Ecb[chan];
    EXICallback callback;
    u32 reg;

    __OSMaskInterrupts(0x80000000u >> interrupt);
    reg = __EXIRegs[chan][0];
    reg &= EXI_0CSR_CLEAR_MASK;
    reg |= EXI_0CSR_TCINT;
    __EXIRegs[chan][0] = reg;

    callback = exi->tcCallback;
    if (callback) {
        OSContext exceptionContext;
        exi->tcCallback = 0;
        CompleteTransfer(chan);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        callback(chan, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

static void EXTIntrruptHandler(s16 interrupt, OSContext* context) {
    s32 chan = (interrupt - __OS_INTERRUPT_EXI_0_EXT) / 3;
    EXIControl* exi;
    EXICallback callback;

    __OSMaskInterrupts((OS_INTERRUPTMASK_EXI_0_EXT | OS_INTERRUPTMASK_EXI_0_EXI) >> (chan * 3));
    exi = &Ecb[chan];
    callback = exi->extCallback;
    exi->state &= ~EXI_STATE_ATTACHED;
    if (callback) {
        OSContext exceptionContext;
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        exi->extCallback = 0;
        callback(chan, context);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void EXIInit(void) {
    while ((__EXIRegs[0][3] & EXI_0CR_TSTART_MASK) == 1 ||
           (__EXIRegs[1][3] & EXI_0CR_TSTART_MASK) == 1 ||
           (__EXIRegs[2][3] & EXI_0CR_TSTART_MASK) == 1) {
    }

    __OSMaskInterrupts(OS_INTERRUPTMASK_EXI);

    __EXIRegs[0][0] = 0;
    __EXIRegs[1][0] = 0;
    __EXIRegs[2][0] = 0;
    __EXIRegs[0][0] = EXI_0CSR_ROMDIS;

    __OSSetInterruptHandler(__OS_INTERRUPT_EXI_0_EXI, (__OSInterruptHandler)EXIIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_EXI_0_TC, (__OSInterruptHandler)TCIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_EXI_0_EXT, (__OSInterruptHandler)EXTIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_EXI_1_EXI, (__OSInterruptHandler)EXIIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_EXI_1_TC, (__OSInterruptHandler)TCIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_EXI_1_EXT, (__OSInterruptHandler)EXTIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_EXI_2_EXI, (__OSInterruptHandler)EXIIntrruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_EXI_2_TC, (__OSInterruptHandler)TCIntrruptHandler);

    EXIGetID(0, 2, &IDSerialPort1);

    if (__OSInIPL) {
        __OSExiWait[1] = 0;
        __OSExiWait[0] = 0;
        Ecb[1].idTime = 0;
        Ecb[0].idTime = 0;
        __EXIProbe(0);
        __EXIProbe(1);
    } else {
        u32 id;
        if (EXIGetID(0, 0, &id) && id == 0x07010000) {
            __OSEnableBarnacle(1, 0);
        } else if (EXIGetID(1, 0, &id) && id == 0x07010000) {
            __OSEnableBarnacle(0, 2);
        }
    }

    OSRegisterVersion(__EXIVersion);
}

BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedCallback) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled = OSDisableInterrupts();
    s32 i;

    if (exi->state & EXI_STATE_LOCKED) {
        if (unlockedCallback) {
            for (i = 0; i < exi->items; i++) {
                if (exi->queue[i].dev == dev) {
                    OSRestoreInterrupts(enabled);
                    return 0;
                }
            }
            exi->queue[exi->items].callback = unlockedCallback;
            exi->queue[exi->items].dev = dev;
            exi->items++;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state |= EXI_STATE_LOCKED;
    exi->dev = dev;
    SetExiInterruptMask(chan, exi);
    OSRestoreInterrupts(enabled);
    return 1;
}

BOOL EXIUnlock(s32 chan) {
    EXIControl* exi = &Ecb[chan];
    BOOL enabled = OSDisableInterrupts();
    EXICallback unlockedCallback;

    if (!(exi->state & EXI_STATE_LOCKED)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    exi->state &= ~EXI_STATE_LOCKED;
    SetExiInterruptMask(chan, exi);

    if (exi->items > 0) {
        unlockedCallback = exi->queue[0].callback;
        if (--exi->items > 0) {
            memmove(&exi->queue[0], &exi->queue[1], exi->items * sizeof(exi->queue[0]));
        }
        unlockedCallback(chan, 0);
    }

    OSRestoreInterrupts(enabled);
    return 1;
}

static void UnlockedHandler(s32 chan, OSContext* context) {
    u32 id;
    EXIGetID(chan, 0, &id);
}

BOOL EXIGetID(s32 chan, u32 dev, u32* id) {
    EXIControl* exi = &Ecb[chan];
    BOOL err;
    u32 cmd;
    s32 startTime;
    BOOL enabled;

    if (chan == 0 && dev == 2 && IDSerialPort1 != 0) {
        *id = IDSerialPort1;
        return 1;
    }

    if (chan < 2 && dev == 0) {
        if (!__EXIProbe(chan)) {
            return 0;
        }
        if (exi->idTime == (s32)__OSExiWait[chan]) {
            *id = exi->id;
            return exi->idTime;
        }
        if (!__EXIAttach(chan, 0)) {
            return 0;
        }
        startTime = __OSExiWait[chan];
    }

    enabled = OSDisableInterrupts();
    err = !EXILock(chan, dev, (chan < 2 && dev == 0) ? (EXICallback)UnlockedHandler : 0);
    if (!err) {
        err = !EXISelect(chan, dev, 0);
        if (!err) {
            cmd = 0;
            err |= !EXIImm(chan, &cmd, 2, 1, 0);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, id, 4, 0, 0);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }
    OSRestoreInterrupts(enabled);

    if (chan < 2 && dev == 0) {
        EXIDetach(chan);
        enabled = OSDisableInterrupts();
        err |= (startTime != (s32)__OSExiWait[chan]);
        if (!err) {
            exi->id = *id;
            exi->idTime = startTime;
        }
        OSRestoreInterrupts(enabled);
        return err ? 0 : exi->idTime;
    }

    return !err;
}
