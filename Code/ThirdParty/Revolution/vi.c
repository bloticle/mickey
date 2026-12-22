#define NULL ((void*)0)

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned long long u64;
typedef int BOOL;

#define TRUE 1
#define FALSE 0

typedef s16 __OSInterrupt;
typedef struct OSContext {
    u8 pad[0x2C8];
} OSContext;

typedef struct OSThreadQueue {
    void* head;
    void* tail;
} OSThreadQueue;

typedef struct OSShutdownFunctionInfo {
    BOOL (*func)(BOOL, u32);
    u32 priority;
    struct OSShutdownFunctionInfo* next;
    struct OSShutdownFunctionInfo* prev;
} OSShutdownFunctionInfo;

typedef void (*VIRetraceCallback)(u32 retraceCount);
typedef void (*VIPositionCallback)(s16 x, s16 y);

typedef struct VITimingInfo {
    u8 equ;
    u16 acv;
    u16 prbOdd;
    u16 prbEven;
    u16 psbOdd;
    u16 psbEven;
    u8 bs1;
    u8 bs2;
    u8 bs3;
    u8 bs4;
    u16 be1;
    u16 be2;
    u16 be3;
    u16 be4;
    u16 nhlines;
    u16 hlw;
    u8 hsy;
    u8 hcs;
    u8 hce;
    u8 hbe640;
    u16 hbs640;
    u8 hbeCCIR656;
    u16 hbsCCIR656;
} VITimingInfo;

typedef struct GXRenderModeObj {
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u32 xFBmode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} GXRenderModeObj;

typedef struct HorVerInfo {
    u16 DispPosX;
    u16 DispPosY;
    u16 DispSizeX;
    u16 DispSizeY;
    u16 AdjustedDispPosX;
    u16 AdjustedDispPosY;
    u16 AdjustedDispSizeY;
    u16 AdjustedPanPosY;
    u16 AdjustedPanSizeY;
    u16 FBSizeX;
    u16 FBSizeY;
    u16 PanPosX;
    u16 PanPosY;
    u16 PanSizeX;
    u16 PanSizeY;
    u32 FBMode;
    u32 nonInter;
    u32 tv;
    u8 wordPerLine;
    u8 std;
    u8 wpl;
    u8 pad2F;
    u32 bufAddr;
    u32 tfbb;
    u32 bfbb;
    u8 xof;
    BOOL black;
    BOOL threeD;
    u32 rbufAddr;
    u32 rtfbb;
    u32 rbfbb;
    const VITimingInfo* timing;
} HorVerInfo;

/* External declarations */
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern void OSInitThreadQueue(OSThreadQueue* queue);
extern void OSSleepThread(OSThreadQueue* queue);
extern void OSWakeupThread(OSThreadQueue* queue);
extern void OSRegisterVersion(const char* id);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo* info);
extern void* __OSSetInterruptHandler(__OSInterrupt interrupt, void (*handler)(__OSInterrupt, OSContext*));
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void OSReport(const char* msg, ...);
extern void OSPanic(const char* file, int line, const char* msg, ...);
extern BOOL fn_805A40A0(int a, int b, int c);
extern void SIRefreshSamplingRate(void);
extern void fn_805AC950(u32 dtv);
extern void fn_805AC9F0(BOOL isEuRgb60);
extern void fn_805ACA30(void);
extern void fn_805ACA90(void);
extern void fn_805ACB00(void);
extern void fn_805ACB70(void);
extern void fn_805ADA50(void);
extern void fn_805ADA60(void);
extern void fn_805ADA80(void);
extern void fn_805ADAE0(void);
extern void __VISetRGBModeImm(void);
extern void fn_805ADB70(void);
extern void fn_805ADBD0(u32 val);
extern void fn_805BC5D0(void* arg, u32 zero);
extern void fn_805BC5E0(void);
extern s8 fn_805D1730(void);
extern u8 fn_805D1890(void);

extern u8 lbl_80772790[];

#define __VIRegs ((volatile u16*)0xCC002000)

#define VI_NTSC      0
#define VI_PAL       1
#define VI_MPAL      2
#define VI_DEBUG     3
#define VI_DEBUG_PAL 4
#define VI_EURGB60   5

#define VI_TVMODE(fmt, mode) (((fmt) << 2) + (mode))

#define VI_NON_INTERLACE 0
#define VI_INTERLACE     1
#define VI_PROGRESSIVE   2
#define VI_3D            3

#define __OS_INTERRUPT_PI_VI 24
#define OS_INTERRUPTMASK_PI_VI 0x80

#define VI_CHANGE_MODE_MASK 0x01
#define VI_DISPLAY_OFFSET_X_MAX 0x28

/* Data / rodata */
const char* __VIVersion = "<< RVL_SDK - VI \trelease build: Dec 11 2009 15:58:44 (0x4302_145) >>";

static BOOL s_firstInit = TRUE;
static u32 s_prevDTVStatus = 999;
static u32 s_prevTvFormat = 999;
static u32 s_prevDimmingFlag = 1;
static u32 s_prevShutdownFlag = 1;

static const VITimingInfo timing[11] = {
    { 6, 240, 24, 25, 3, 2, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 162, 373, 122, 412 },
    { 6, 240, 24, 24, 4, 4, 12, 12, 12, 12, 520, 520, 520, 520, 526, 429, 64, 71, 105, 162, 373, 122, 412 },
    { 5, 287, 35, 36, 1, 0, 13, 12, 11, 10, 619, 618, 617, 620, 625, 432, 64, 75, 106, 172, 380, 133, 420 },
    { 5, 287, 33, 33, 2, 2, 13, 11, 13, 11, 619, 621, 619, 621, 624, 432, 64, 75, 106, 172, 380, 133, 420 },
    { 6, 240, 24, 25, 3, 2, 16, 15, 14, 13, 518, 517, 516, 519, 525, 429, 64, 78, 112, 162, 373, 122, 412 },
    { 6, 240, 24, 24, 4, 4, 16, 14, 16, 14, 518, 520, 518, 520, 526, 429, 64, 78, 112, 162, 373, 122, 412 },
    { 12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 162, 373, 122, 412 },
    { 12, 480, 44, 44, 10, 10, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 168, 379, 122, 412 },
    { 6, 241, 24, 25, 1, 0, 12, 13, 12, 13, 520, 519, 520, 519, 525, 429, 64, 71, 105, 159, 370, 122, 412 },
    { 12, 480, 48, 48, 6, 6, 24, 24, 24, 24, 1038, 1038, 1038, 1038, 1050, 429, 64, 71, 105, 180, 391, 122, 412 },
    { 10, 576, 62, 62, 6, 6, 20, 20, 20, 20, 1240, 1240, 1240, 1240, 1250, 432, 64, 75, 106, 172, 380, 122, 412 },
};

static const u16 taps[25] = {
    496, 476, 430, 372, 297, 219, 142, 70, 12,
    226, 203, 192, 196, 207, 222, 236, 252,
    8, 15, 19, 19, 15, 12, 8, 1
};

/* BSS */
static u16 regs[60];
static u16 shdwRegs[60];
static HorVerInfo HorVer;
static u32 s_dimArr[10];

/* SBSS */
static BOOL IsInitialized;
static u32 s_halfLineCount;
static BOOL s_checkHalfLine;
static BOOL s_dimInitFlag;
static volatile u32 s_dimmingCountLimit;
static u32 s_dimmingLimitInit;
static u32 s_shutdownCountLimit;
static volatile u32 s_dimmingCount;
static u32 s_shutdownCount;
static BOOL s_dimmingActive;
static VIPositionCallback PositionCallback;
static s16 displayOffsetH;
static s16 displayOffsetV;
static volatile u32 changeMode;
static volatile u64 shdwChanged;
static volatile u64 regsChanged;
static volatile u32 changed;
static u32 fbSet;
static const VITimingInfo* s_customTiming;
static u32 s_retraceCountAtReset;
static BOOL s_needDimOn;
static BOOL s_needDimOff;
static BOOL messagePrinted;
static u32 currentFb;
static u32 currBufAddr;
static u32 currTvMode;
static const VITimingInfo* currTiming;
static BOOL s_isCustomH;
static VIRetraceCallback PreCB;
static VIRetraceCallback PostCB;
static OSThreadQueue retraceQueue;
static BOOL s_dimEnable2;
static BOOL s_dimEnable1;
static s32 s_timeToDimming;
static BOOL s_enableShutdown;
static BOOL s_enableDimming;
static BOOL s_flushFlag;
static BOOL s_retraceFlag;
static volatile u32 retraceCount;
static u32 s_3in1Mask;

static BOOL OnShutdown(BOOL final, u32 event);
static void __VIInit(u32 mode);
static void VIGetCurrentPosition(u32 h, u32 v, s16* x, s16* y);
static void setFbbRegs(HorVerInfo* hv, u32* tfbb, u32* bfbb, u32* rtfbb, u32* rbfbb);
static void setHorizontalRegs(const VITimingInfo* tm, u16 dispPosX, u16 dispSizeX);
static void setVerticalRegs(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, BOOL black);

static OSShutdownFunctionInfo ShutdownFunctionInfo = {
    OnShutdown,
    127,
    NULL,
    NULL
};

static inline s32 getCntlzw64(u64 val) {
    u32 hi = (u32)(val >> 32);
    u32 lo = (u32)(val & 0xFFFFFFFFULL);
    int n = __cntlzw(hi);
    return (n < 32) ? n : (__cntlzw(lo) + 32);
}

static inline u32 getTvFormat(u32 tvMode) {
    switch (tvMode) {
    case 0:
    case 3:
    case 6:
    case 7:
    case 8:
        return 0;
    case 1:
    case 4:
        return 1;
    case 2:
    case 5:
        return tvMode;
    default:
        return tvMode;
    }
}

static inline void getCurrentFieldEvenOdd(u32* field, u32* vcount, u32* hcount) {
    u32 h;
    u32 v;
    u32 h2;
    const VITimingInfo* tm;
    u32 halfLine;

    v = __VIRegs[22] & 0x7FF;
    do {
        h2 = v;
        h = __VIRegs[23] & 0x7FF;
        v = __VIRegs[22] & 0x7FF;
    } while (h2 != v);

    tm = currTiming;
    halfLine = 2 * (v - 1) + (h - 1) / tm->hlw;
    *vcount = v;
    *hcount = h;
    *field = (halfLine < tm->nhlines) ? 1 : 0;
}

static inline void setDimmingThreshold(u32 tvFormat) {
    if (tvFormat == 1) {
        switch (s_timeToDimming) {
        case 1:
            s_dimmingLimitInit = 30000;
            break;
        case 2:
            s_dimmingLimitInit = 45000;
            break;
        default:
            s_dimmingLimitInit = 15000;
            break;
        }
        s_shutdownCountLimit = 90000;
    } else {
        switch (s_timeToDimming) {
        case 1:
            s_dimmingLimitInit = 36000;
            break;
        case 2:
            s_dimmingLimitInit = 54000;
            break;
        default:
            s_dimmingLimitInit = 18000;
            break;
        }
        s_shutdownCountLimit = 108000;
    }
}

static BOOL OnShutdown(BOOL final, u32 event) {
    BOOL enabled;
    u32 i;
    u64 mask;

    if (!final) {
        switch (event) {
        case 1:
        case 2:
        case 3:
            if (s_firstInit) {
                fn_805ADB70();
                enabled = OSDisableInterrupts();
                changed |= changeMode;
                changeMode = 0;
                regsChanged |= shdwChanged;
                while (shdwChanged != 0) {
                    i = getCntlzw64(shdwChanged);
                    regs[i] = shdwRegs[i];
                    mask = ((u64)1) << (63 - i);
                    shdwChanged &= ~mask;
                }
                s_retraceFlag = 1;
                s_flushFlag = 1;
                currBufAddr = HorVer.bufAddr;
                OSRestoreInterrupts(enabled);
                s_retraceCountAtReset = retraceCount;
                s_firstInit = 0;
                return FALSE;
            }
            if (s_retraceCountAtReset == retraceCount) {
                return FALSE;
            }
            return TRUE;
        case 4:
        case 5:
        case 6:
        case 0:
            fn_805ADA50();
            return TRUE;
        default:
            break;
        }
    }
    return TRUE;
}

static void __VIRetraceHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;
    u16 viReg;
    u32 inter = 0;
    u32 i;
    u64 mask;
    u32 dtv;
    u32 format;
    u32 bit;
    u32 v, h;
    u32 halfLine;
    const VITimingInfo* tm;
    BOOL updated;

    (void)interrupt;

    viReg = __VIRegs[24];
    if (viReg & 0x8000) {
        __VIRegs[24] = viReg & ~0x8000;
        inter |= 1;
    }
    viReg = __VIRegs[26];
    if (viReg & 0x8000) {
        __VIRegs[26] = viReg & ~0x8000;
        inter |= 2;
    }
    viReg = __VIRegs[28];
    if (viReg & 0x8000) {
        __VIRegs[28] = viReg & ~0x8000;
        inter |= 4;
    }
    viReg = __VIRegs[30];
    if (viReg & 0x8000) {
        __VIRegs[30] = viReg & ~0x8000;
        inter |= 8;
    }

    if ((inter & 4) || (inter & 8)) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        if (PositionCallback) {
            s16 x, y;
            u32 h2;
            h = __VIRegs[22] & 0x7FF;
            do {
                h2 = h;
                v = __VIRegs[23] & 0x7FF;
                h = __VIRegs[22] & 0x7FF;
            } while (h2 != h);
            VIGetCurrentPosition(v, h, &x, &y);
            PositionCallback(x, y);
        }
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
        return;
    }

    retraceCount++;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (PreCB) {
        PreCB(retraceCount);
    }

    if (s_checkHalfLine) {
        u16 v2;
        u32 h2;
        h = __VIRegs[22] & 0x7FF;
        do {
            h2 = h;
            v2 = __VIRegs[23] & 0x7FF;
            h = __VIRegs[22] & 0x7FF;
        } while (h2 != h);
        (void)v2;
        if (h != 1 && h != (currTiming->nhlines >> 1) + 1) {
            s_halfLineCount++;
        }
    }

    if (s_flushFlag) {
        updated = TRUE;
        if (changed == 1) {
            u32 h2;
            h = __VIRegs[22] & 0x7FF;
            do {
                h2 = h;
                v = __VIRegs[23] & 0x7FF;
                h = __VIRegs[22] & 0x7FF;
            } while (h2 != h);
            tm = currTiming;
            halfLine = 2 * (h - 1) + (v - 1) / tm->hlw;
            if (halfLine >= tm->nhlines) {
                updated = FALSE;
            }
        }
        if (updated) {
            while (regsChanged != 0) {
                i = getCntlzw64(regsChanged);
                __VIRegs[i] = regs[i];
                mask = ((u64)1) << (63 - i);
                regsChanged &= ~mask;
            }
            changed = 0;
            currTiming = HorVer.timing;
            currTvMode = HorVer.tv;
            currentFb = currBufAddr;
            s_flushFlag = 0;
            SIRefreshSamplingRate();
        }
    }

    {
        BOOL level = OSDisableInterrupts();
        dtv = __VIRegs[55] & 3;
        OSRestoreInterrupts(level);
        dtv &= 1;
        if (dtv != s_prevDTVStatus) {
            fn_805AC950(dtv);
        }
        s_prevDTVStatus = dtv;
    }

    {
        BOOL level = OSDisableInterrupts();
        format = getTvFormat(currTvMode);
        OSRestoreInterrupts(level);
        if (format != s_prevTvFormat) {
            if (format == 5) {
                fn_805AC9F0(TRUE);
            } else {
                fn_805AC9F0(FALSE);
            }
            setDimmingThreshold(format);
            s_dimmingCount = 0;
            s_shutdownCount = 0;
        }
        s_prevTvFormat = format;
    }

    if (s_retraceFlag) {
        while (s_3in1Mask != 0) {
            bit = 1u << (31 - __cntlzw(s_3in1Mask));
            switch (bit) {
            case 0x01: fn_805ACA30(); break;
            case 0x02: fn_805ACA90(); break;
            case 0x04: fn_805ACB00(); break;
            case 0x08: fn_805ACB70(); break;
            case 0x10: fn_805ADA60(); break;
            case 0x20: fn_805ADA80(); break;
            case 0x40: fn_805ADAE0(); break;
            case 0x80: __VISetRGBModeImm(); break;
            }
            s_3in1Mask &= ~bit;
        }
        s_retraceFlag = 0;
    }

    if (PostCB) {
        OSClearContext(&exceptionContext);
        PostCB(retraceCount);
    }

    OSWakeupThread(&retraceQueue);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);

    if (s_dimInitFlag == 1 && fn_805A40A0(0, 0, 0) == 1) {
        s_dimInitFlag = 0;
        s_dimmingCount = 0;
    }

    for (i = 0; i < 10; i++) {
        if (s_dimArr[i] == 0) {
            s_dimArr[0] = 0;
            break;
        }
    }

    if (s_dimEnable2 && s_dimEnable1 && s_dimArr[0]) {
        if (s_enableDimming == 1 && s_dimmingCount < 0xFFFFFFFF) {
            s_dimmingCount++;
        }
        if (s_enableShutdown == 1 && s_shutdownCount < 0xFFFFFFFF) {
            s_shutdownCount++;
        }
    } else {
        if (s_dimmingCount >= s_dimmingCountLimit) {
            s_needDimOff = TRUE;
        }
        if (s_shutdownCount >= s_shutdownCountLimit) {
            fn_805BC5E0();
        }
        s_dimmingCount = 0;
        s_shutdownCount = 0;
        s_dimmingCountLimit = s_dimmingLimitInit;
    }

    if (s_prevDimmingFlag != s_enableDimming) {
        if (s_enableDimming == 0 && s_dimmingCount >= s_dimmingCountLimit) {
            s_needDimOff = TRUE;
        }
        s_dimmingCount = 0;
        s_dimmingCountLimit = s_dimmingLimitInit;
    }

    if (s_dimmingCount == s_dimmingCountLimit) {
        s_needDimOn = TRUE;
    }

    if (s_needDimOff && fn_805A40A0(0, 2, 2) == 1) {
        s_needDimOff = FALSE;
        s_dimmingActive = FALSE;
    }
    if (s_needDimOn && fn_805A40A0(1, 2, 2) == 1) {
        s_needDimOn = FALSE;
        s_dimmingActive = TRUE;
    }

    if (s_prevShutdownFlag != s_enableShutdown) {
        if (s_enableShutdown == 0 && s_shutdownCount >= s_shutdownCountLimit) {
            fn_805BC5E0();
        }
        s_shutdownCount = 0;
    }

    if (s_shutdownCount == s_shutdownCountLimit) {
        fn_805BC5D0(lbl_80772790, 0);
    }

    s_dimEnable2 = TRUE;
    s_dimEnable1 = TRUE;
    for (i = 0; i < 10; i++) {
        s_dimArr[i] = 1;
    }

    s_prevDimmingFlag = s_enableDimming;
    s_prevShutdownFlag = s_enableShutdown;
    if (s_dimmingLimitInit > s_dimmingCount && !s_dimmingActive) {
        s_dimmingCountLimit = s_dimmingLimitInit;
    }
}

VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback) {
    VIRetraceCallback old = PreCB;
    BOOL enabled = OSDisableInterrupts();
    PreCB = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback) {
    VIRetraceCallback old = PostCB;
    BOOL enabled = OSDisableInterrupts();
    PostCB = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

static const VITimingInfo* getTiming(u32 mode) {
    switch (mode) {
    case 0: return &timing[0];
    case 1: return &timing[1];
    case 4: return &timing[2];
    case 5: return &timing[3];
    case 20: return &timing[0];
    case 21: return &timing[1];
    case 8: return &timing[4];
    case 9: return &timing[5];
    case 2:
    case 10:
    case 22:
        return &timing[6];
    case 3: return &timing[7];
    case 16: return &timing[2];
    case 17: return &timing[3];
    case 24: return &timing[8];
    case 26: return &timing[9];
    case 6: return &timing[10];
    case 28:
    case 29:
    case 30:
    case 34:
        return s_customTiming;
    default:
        return NULL;
    }
}

static void __VIInit(u32 mode) {
    const VITimingInfo* tm;
    u32 nonInter;
    u32 tv;
    volatile u32 i;
    u16 hct, vct;
    u16 vtr, vto, vte;

    nonInter = mode & 3;
    tv = mode >> 2;
    *(u32*)0x800000CC = tv;

    tm = getTiming(mode);
    __VIRegs[1] = 2;
    for (i = 0; i < 1000; i++) {
    }
    __VIRegs[1] = 0;

    __VIRegs[3] = tm->hlw;
    __VIRegs[2] = (u16)(tm->hce | (tm->hcs << 8));
    __VIRegs[5] = (u16)(tm->hsy | (tm->hbe640 << 7));
    __VIRegs[4] = (u16)(tm->hbs640 << 1);
    if (!s_isCustomH) {
        __VIRegs[57] = (u16)(tm->hbeCCIR656 | 0x8000);
        __VIRegs[58] = tm->hbsCCIR656;
    }
    __VIRegs[0] = tm->equ;

    __VIRegs[7] = (u16)(tm->prbOdd + 2 * tm->acv - 2);
    __VIRegs[6] = (u16)(tm->psbOdd + 2);
    __VIRegs[9] = (u16)(tm->prbEven + 2 * tm->acv - 2);
    __VIRegs[8] = (u16)(tm->psbEven + 2);

    __VIRegs[11] = (u16)(tm->bs1 | (tm->be1 << 5));
    __VIRegs[10] = (u16)(tm->bs3 | (tm->be3 << 5));
    __VIRegs[13] = (u16)(tm->bs2 | (tm->be2 << 5));
    __VIRegs[12] = (u16)(tm->bs4 | (tm->be4 << 5));

    __VIRegs[36] = 0x2828;
    __VIRegs[27] = 1;
    __VIRegs[26] = 0x1001;

    hct = (u16)(tm->hlw + 1);
    vct = (u16)((tm->nhlines >> 1) + 1);
    __VIRegs[25] = hct;
    __VIRegs[24] = (u16)(vct | 0x1000);

    tv = (tv >= 1 && tv <= 3) ? tv : 0;
    if (nonInter == 0 || nonInter == 1) {
        vtr = (u16)((tv << 8) | ((nonInter & 1) << 2) | 1);
        __VIRegs[1] = vtr;
        __VIRegs[54] = 0;
    } else {
        vtr = (u16)((tv << 8) | 5);
        __VIRegs[1] = vtr;
        __VIRegs[54] = 1;
    }
    (void)vto;
    (void)vte;
}

static inline void AdjustPosition(u16 acv) {
    s32 coeff, frac;
    s16 temp;

    temp = (s16)(HorVer.DispPosX + displayOffsetH);
    HorVer.AdjustedDispPosX = (u16)((temp > 720 - HorVer.DispSizeX) ? (720 - HorVer.DispSizeX) : (temp < 0 ? 0 : temp));

    coeff = (HorVer.FBMode == 1) ? 2 : 1;
    frac = HorVer.DispPosY & 1;

    HorVer.AdjustedDispPosY = (u16)(((s16)HorVer.DispPosY + displayOffsetV > frac) ? ((s16)HorVer.DispPosY + displayOffsetV) : frac);

    {
        s32 top = (s16)HorVer.DispPosY + displayOffsetV - frac;
        s32 bottom = (s16)HorVer.DispPosY + (s16)HorVer.DispSizeY + displayOffsetV - 2 * acv + frac;
        s32 padTop = (top < 0) ? -top : 0;
        s32 padBottom = (bottom > 0) ? bottom : 0;
        HorVer.AdjustedDispSizeY = (u16)(HorVer.DispSizeY - padTop - padBottom);
    }
    {
        s32 top = (s16)HorVer.DispPosY + displayOffsetV - frac;
        s32 bottom = (s16)HorVer.DispPosY + (s16)HorVer.DispSizeY + displayOffsetV - 2 * acv + frac;
        s32 panTop = (top < 0) ? (-top / coeff) : 0;
        s32 panBottom = (bottom > 0) ? (bottom / coeff) : 0;
        HorVer.AdjustedPanPosY = (u16)(HorVer.PanPosY + panTop);
        HorVer.AdjustedPanSizeY = (u16)(HorVer.PanSizeY - panTop - panBottom);
    }
}

static inline void ImportAdjustingValues(void) {
    displayOffsetH = fn_805D1730();
    displayOffsetV = 0;
}

void VIInit(void) {
    u32 tvInBootrom;
    u16 dcr;
    u32 scanMode;
    u32 tv;
    u32 fmt;
    BOOL level;
    const VITimingInfo* tm;
    u32 prev;

    if (IsInitialized) {
        return;
    }

    OSRegisterVersion(__VIVersion);
    IsInitialized = TRUE;

    if (!(__VIRegs[1] & 1)) {
        __VIInit(0);
    }

    retraceCount = 0;
    changed = 0;
    shdwChanged = 0;
    regsChanged = 0;
    changeMode = 0;
    fbSet = 0;
    s_flushFlag = 0;
    s_retraceFlag = 0;

    __VIRegs[39] = (u16)(taps[0] | (taps[1] << 10));
    __VIRegs[38] = (u16)((taps[1] >> 6) | (taps[2] << 4));
    __VIRegs[41] = (u16)(taps[3] | (taps[4] << 10));
    __VIRegs[40] = (u16)((taps[4] >> 6) | (taps[5] << 4));
    __VIRegs[43] = (u16)(taps[6] | (taps[7] << 10));
    __VIRegs[42] = (u16)((taps[7] >> 6) | (taps[8] << 4));
    __VIRegs[45] = (u16)(taps[9] | (taps[10] << 8));
    __VIRegs[44] = (u16)(taps[11] | (taps[12] << 8));
    __VIRegs[47] = (u16)(taps[13] | (taps[14] << 8));
    __VIRegs[46] = (u16)(taps[15] | (taps[16] << 8));
    __VIRegs[49] = (u16)(taps[17] | (taps[18] << 8));
    __VIRegs[48] = (u16)(taps[19] | (taps[20] << 8));
    __VIRegs[51] = (u16)(taps[21] | (taps[22] << 8));
    __VIRegs[50] = (u16)(taps[23] | (taps[24] << 8));
    __VIRegs[56] = 640;

    ImportAdjustingValues();

    tvInBootrom = *(u32*)0x800000CC;
    dcr = __VIRegs[1];

    level = OSDisableInterrupts();
    if ((u32)(__VIRegs[54] & 1) == 1) {
        scanMode = 2;
    } else {
        scanMode = (((__VIRegs[1] & 4) >> 2) ? 1 : 0);
    }
    OSRestoreInterrupts(level);

    HorVer.nonInter = scanMode;
    tv = (dcr >> 8) & 3;
    HorVer.tv = tv;
    if (tvInBootrom == 5 || (tvInBootrom == 1 && tv == 0)) {
        HorVer.tv = 5;
    }

    tm = getTiming(VI_TVMODE(HorVer.tv, HorVer.nonInter));
    HorVer.timing = tm;
    currTiming = tm;
    currTvMode = HorVer.tv;

    shdwRegs[1] = dcr;
    HorVer.DispSizeX = 640;
    HorVer.DispSizeY = (u16)(tm->acv * 2);
    HorVer.DispPosX = (u16)((720 - 640) / 2);
    HorVer.DispPosY = 0;
    AdjustPosition(tm->acv);

    HorVer.FBSizeX = 640;
    HorVer.FBSizeY = (u16)(tm->acv * 2);
    HorVer.PanPosX = 0;
    HorVer.PanPosY = 0;
    HorVer.PanSizeX = 640;
    HorVer.PanSizeY = (u16)(tm->acv * 2);
    HorVer.FBMode = 0;
    HorVer.wordPerLine = 40;
    HorVer.std = 40;
    HorVer.wpl = 40;
    HorVer.xof = 0;
    HorVer.black = TRUE;
    HorVer.threeD = FALSE;

    OSInitThreadQueue(&retraceQueue);

    __VIRegs[24] &= ~0x8000;
    __VIRegs[26] &= ~0x8000;

    PreCB = NULL;
    PostCB = NULL;

    __OSSetInterruptHandler(__OS_INTERRUPT_PI_VI, __VIRetraceHandler);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_VI);
    OSRegisterShutdownFunction(&ShutdownFunctionInfo);

    level = OSDisableInterrupts();
    fmt = getTvFormat(currTvMode);
    OSRestoreInterrupts(level);

    if (fmt == 1) {
        s_dimmingCountLimit = 15000;
        s_dimmingLimitInit = 15000;
        s_shutdownCountLimit = 90000;
    } else {
        s_dimmingCountLimit = 18000;
        s_dimmingLimitInit = 18000;
        s_shutdownCountLimit = 108000;
    }

    s_dimmingCount = 0;
    s_shutdownCount = 0;
    s_timeToDimming = 0;
    s_dimInitFlag = 1;
    s_dimmingActive = 0;

    prev = s_enableDimming;
    s_enableDimming = fn_805D1890() ? TRUE : FALSE;
    (void)prev;

    {
        u32 prevShut = s_enableShutdown;
        s_enableShutdown = FALSE;
        fn_805ADBD0(prevShut);
    }
}

void VIWaitForRetrace(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 count = retraceCount;
    do {
        OSSleepThread(&retraceQueue);
    } while (count == retraceCount);
    OSRestoreInterrupts(enabled);
}

static void setFbbRegs(HorVerInfo* hv, u32* tfbb, u32* bfbb, u32* rtfbb, u32* rbfbb) {
    u32 shifted;
    u32 bytesPerLine;

    bytesPerLine = (u32)hv->wordPerLine * 32;
    *tfbb = hv->bufAddr + (u32)(hv->PanPosX >> 4) * 32 + bytesPerLine * hv->AdjustedPanPosY;
    *bfbb = (hv->FBMode == 0) ? *tfbb : (*tfbb + bytesPerLine);

    if (((s32)hv->AdjustedDispPosY % 2) == 1) {
        u32 tmp = *tfbb;
        *tfbb = *bfbb;
        *bfbb = tmp;
    }

    *tfbb &= 0x3FFFFFFF;
    *bfbb &= 0x3FFFFFFF;

    if (hv->threeD) {
        *rtfbb = hv->rbufAddr + (u32)(hv->PanPosX >> 4) * 32 + bytesPerLine * hv->AdjustedPanPosY;
        *rbfbb = (hv->FBMode == 0) ? *rtfbb : (*rtfbb + bytesPerLine);

        if (((s32)hv->AdjustedDispPosY % 2) == 1) {
            u32 tmp = *rtfbb;
            *rtfbb = *rbfbb;
            *rbfbb = tmp;
        }

        *rtfbb &= 0x3FFFFFFF;
        *rbfbb &= 0x3FFFFFFF;
    }

    shifted = 0;
    if (*tfbb >= 0x01000000 || *bfbb >= 0x01000000 || *rtfbb >= 0x01000000 || *rbfbb >= 0x01000000) {
        shifted = 1;
    }
    if (shifted) {
        *tfbb >>= 5;
        *bfbb >>= 5;
        *rtfbb >>= 5;
        *rbfbb >>= 5;
    }

    shdwRegs[15] = (u16)(*tfbb & 0xFFFF);
    shdwChanged |= ((u64)1) << (63 - 15);
    shdwRegs[14] = (u16)((*tfbb >> 16) | (hv->xof << 8) | (shifted << 12));
    shdwChanged |= ((u64)1) << (63 - 14);
    shdwRegs[19] = (u16)(*bfbb & 0xFFFF);
    shdwChanged |= ((u64)1) << (63 - 19);
    shdwRegs[18] = (u16)(*bfbb >> 16);
    shdwChanged |= ((u64)1) << (63 - 18);

    if (hv->threeD) {
        shdwRegs[17] = (u16)(*rtfbb & 0xFFFF);
        shdwChanged |= ((u64)1) << (63 - 17);
        shdwRegs[16] = (u16)(*rtfbb >> 16);
        shdwChanged |= ((u64)1) << (63 - 16);
        shdwRegs[21] = (u16)(*rbfbb & 0xFFFF);
        shdwChanged |= ((u64)1) << (63 - 21);
        shdwRegs[20] = (u16)(*rbfbb >> 16);
        shdwChanged |= ((u64)1) << (63 - 20);
    }
}

static void setHorizontalRegs(const VITimingInfo* tm, u16 dispPosX, u16 dispSizeX) {
    u32 dce;
    u32 hbe, hbs;

    shdwRegs[3] = tm->hlw;
    shdwChanged |= ((u64)1) << (63 - 3);
    shdwRegs[2] = (u16)(tm->hce | (tm->hcs << 8));
    shdwChanged |= ((u64)1) << (63 - 2);

    if (HorVer.tv == 8) {
        hbe = tm->hbe640 + 172;
        hbs = tm->hbs640;
    } else {
        dce = 720 - dispSizeX;
        hbe = dispPosX + tm->hbe640 - 40;
        hbs = dispPosX + tm->hbs640 + 40 - dce;
    }

    shdwRegs[5] = (u16)(tm->hsy | ((hbe & 0x1FF) << 7));
    shdwChanged |= ((u64)1) << (63 - 5);
    shdwRegs[4] = (u16)((hbe >> 9) | (hbs << 1));
    shdwChanged |= ((u64)1) << (63 - 4);
}

static void setVerticalRegs(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, BOOL black) {
    u16 actualPrbOdd, actualPrbEven;
    u16 actualPsbOdd, actualPsbEven;
    u16 actualAcv;
    u16 c, d;

    if (HorVer.nonInter == 2 || HorVer.nonInter == 3) {
        c = 1;
        d = 2;
    } else {
        c = 2;
        d = 1;
    }

    if (((s32)dispPosY % 2) == 0) {
        actualPrbOdd = (u16)(prbOdd + d * dispPosY);
        actualPsbOdd = (u16)(psbOdd + d * (c * acv - dispSizeY - dispPosY));
        actualPrbEven = (u16)(prbEven + d * dispPosY);
        actualPsbEven = (u16)(psbEven + d * (c * acv - dispSizeY - dispPosY));
    } else {
        actualPrbOdd = (u16)(prbEven + d * dispPosY);
        actualPsbOdd = (u16)(psbEven + d * (c * acv - dispSizeY - dispPosY));
        actualPrbEven = (u16)(prbOdd + d * dispPosY);
        actualPsbEven = (u16)(psbOdd + d * (c * acv - dispSizeY - dispPosY));
    }

    actualAcv = (u16)(dispSizeY / c);
    if (black) {
        u32 offset = (u32)(actualAcv * 2) - 2;
        actualPsbOdd = (u16)(actualPsbOdd + 2);
        actualPsbEven = (u16)(actualPsbEven + 2);
        actualPrbOdd = (u16)(actualPrbOdd + offset);
        actualPrbEven = (u16)(actualPrbEven + offset);
        actualAcv = 0;
    }

    shdwRegs[0] = (u16)(equ | (actualAcv << 4));
    shdwChanged |= ((u64)1) << (63 - 0);
    shdwRegs[7] = actualPrbOdd;
    shdwChanged |= ((u64)1) << (63 - 7);
    shdwRegs[6] = actualPsbOdd;
    shdwChanged |= ((u64)1) << (63 - 6);
    shdwRegs[9] = actualPrbEven;
    shdwChanged |= ((u64)1) << (63 - 9);
    shdwRegs[8] = actualPsbEven;
    shdwChanged |= ((u64)1) << (63 - 8);
}

void VIConfigure(const GXRenderModeObj* rm) {
    BOOL enabled;
    u32 newNonInter;
    u32 tvInBootrom;
    u32 tv;
    const VITimingInfo* tm;
    u16 hct, vct;
    u16 dcr, clk;
    u16 wpl;
    u32 tmp;

    enabled = OSDisableInterrupts();
    newNonInter = rm->viTVmode & 3;
    if (HorVer.nonInter != newNonInter) {
        changeMode = 1;
        HorVer.nonInter = newNonInter;
    }

    tv = rm->viTVmode >> 2;
    tvInBootrom = *(u32*)0x800000CC;

    if (tv == 4 && !messagePrinted) {
        messagePrinted = TRUE;
        OSReport("***************************************\n");
        OSReport(" ! ! ! C A U T I O N ! ! !             \n");
        OSReport("This TV format \"DEBUG_PAL\" is only for \n");
        OSReport("temporary solution until PAL DAC board \n");
        OSReport("is available. Please do NOT use this   \n");
        OSReport("mode in real games!!!                  \n");
        OSReport("***************************************\n");
    }

    if ((tvInBootrom == 1 || tvInBootrom == 5) && (tv != 1 && tv != 5)) {
        OSPanic("vi.c", 2651, "VIConfigure(): Tried to change mode from (%d) to (%d), which is forbidden\n", tvInBootrom, tv);
    }

    if (tv == 0 || tv == 2) {
        HorVer.tv = tvInBootrom;
    } else {
        HorVer.tv = tv;
    }

    HorVer.DispPosX = rm->viXOrigin;
    HorVer.DispPosY = (HorVer.nonInter == 1) ? (u16)(rm->viYOrigin * 2) : rm->viYOrigin;
    HorVer.DispSizeX = rm->viWidth;
    HorVer.FBSizeX = rm->fbWidth;
    HorVer.FBSizeY = rm->xfbHeight;
    HorVer.FBMode = rm->xFBmode;
    HorVer.PanSizeX = rm->fbWidth;
    HorVer.PanSizeY = rm->xfbHeight;
    HorVer.PanPosX = 0;
    HorVer.PanPosY = 0;
    if (HorVer.nonInter != 2 && HorVer.nonInter != 3 && HorVer.FBMode == 0) {
        HorVer.DispSizeY = (u16)(rm->viHeight * 2);
    } else {
        HorVer.DispSizeY = rm->viHeight;
    }

    HorVer.threeD = (HorVer.nonInter == 3) ? TRUE : FALSE;
    tm = getTiming(VI_TVMODE(HorVer.tv, HorVer.nonInter));
    HorVer.timing = tm;

    AdjustPosition(tm->acv);

    hct = (u16)((tm->nhlines & 1) ? tm->hlw : 0);
    vct = (u16)((tm->nhlines >> 1) + 1);
    shdwRegs[25] = (u16)(hct + 1);
    shdwChanged |= ((u64)1) << (63 - 25);
    shdwRegs[24] = (u16)(vct | 0x1000);
    shdwChanged |= ((u64)1) << (63 - 24);

    dcr = shdwRegs[1];
    clk = shdwRegs[54];
    if (HorVer.nonInter == 2 || HorVer.nonInter == 3) {
        dcr = (u16)((dcr & ~4) | 4);
        clk = (HorVer.tv == 8) ? (u16)(clk & ~1) : (u16)((clk & ~1) | 1);
    } else {
        dcr = (u16)((dcr & ~4) | ((HorVer.nonInter & 1) << 2));
        clk = (u16)(clk & ~1);
    }
    dcr = (u16)((dcr & ~8) | (HorVer.threeD << 3));
    if (HorVer.tv >= 1 && HorVer.tv <= 3) {
        dcr = (u16)((dcr & ~0x300) | (HorVer.tv << 8));
    } else {
        dcr = (u16)(dcr & ~0x300);
    }

    shdwRegs[1] = dcr;
    shdwChanged |= ((u64)1) << (63 - 1);
    shdwRegs[54] = clk;
    shdwChanged |= ((u64)1) << (63 - 54);

    {
        u32 fbSizeX = HorVer.threeD ? (u32)(HorVer.FBSizeX * 2) : (u32)HorVer.FBSizeX;
        if (fbSizeX < HorVer.DispSizeX) {
            u32 hsr = ((fbSizeX << 8) + HorVer.DispSizeX - 1) / HorVer.DispSizeX;
            shdwRegs[37] = (u16)(hsr | 0x1000);
            shdwChanged |= ((u64)1) << (63 - 37);
            shdwRegs[56] = (u16)fbSizeX;
            shdwChanged |= ((u64)1) << (63 - 56);
        } else {
            shdwRegs[37] = 0x100;
            shdwChanged |= ((u64)1) << (63 - 37);
        }
    }

    setHorizontalRegs(tm, HorVer.AdjustedDispPosX, HorVer.DispSizeX);

    shdwRegs[11] = (u16)(tm->bs1 | (tm->be1 << 5));
    shdwChanged |= ((u64)1) << (63 - 11);
    shdwRegs[10] = (u16)(tm->bs3 | (tm->be3 << 5));
    shdwChanged |= ((u64)1) << (63 - 10);
    shdwRegs[13] = (u16)(tm->bs2 | (tm->be2 << 5));
    shdwChanged |= ((u64)1) << (63 - 13);
    shdwRegs[12] = (u16)(tm->bs4 | (tm->be4 << 5));
    shdwChanged |= ((u64)1) << (63 - 12);

    wpl = (u16)((HorVer.FBSizeX + 15) / 16);
    HorVer.wordPerLine = (u8)wpl;
    HorVer.std = (HorVer.FBMode == 0) ? (u8)wpl : (u8)(wpl * 2);
    HorVer.xof = (u8)(HorVer.PanPosX & 15);
    tmp = (u32)(wpl + HorVer.xof);
    HorVer.wpl = (u8)((tmp + 15) / 16);
    shdwRegs[36] = (u16)(HorVer.std | (HorVer.wpl << 8));
    shdwChanged |= ((u64)1) << (63 - 36);

    if (fbSet) {
        setFbbRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
    }

    setVerticalRegs(HorVer.AdjustedDispPosY, HorVer.AdjustedDispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.black);
    OSRestoreInterrupts(enabled);
}

void VIConfigurePan(u16 xOrg, u16 yOrg, u16 width, u16 height) {
    BOOL enabled = OSDisableInterrupts();
    const VITimingInfo* tm;
    u16 wpl;
    u32 tmp;

    HorVer.PanPosX = xOrg;
    HorVer.PanPosY = yOrg;
    HorVer.PanSizeX = width;
    HorVer.PanSizeY = height;

    if (HorVer.nonInter != 2 && HorVer.nonInter != 3 && HorVer.FBMode == 0) {
        HorVer.DispSizeY = (u16)(height * 2);
    } else {
        HorVer.DispSizeY = height;
    }

    tm = HorVer.timing;
    AdjustPosition(tm->acv);

    {
        u32 fbSizeX = HorVer.threeD ? (u32)(HorVer.FBSizeX * 2) : (u32)HorVer.FBSizeX;
        if (fbSizeX < HorVer.DispSizeX) {
            u32 hsr = ((fbSizeX << 8) + HorVer.DispSizeX - 1) / HorVer.DispSizeX;
            shdwRegs[37] = (u16)(hsr | 0x1000);
            shdwChanged |= ((u64)1) << (63 - 37);
            shdwRegs[56] = (u16)fbSizeX;
            shdwChanged |= ((u64)1) << (63 - 56);
        } else {
            shdwRegs[37] = 0x100;
            shdwChanged |= ((u64)1) << (63 - 37);
        }
    }

    wpl = (u16)((HorVer.FBSizeX + 15) / 16);
    HorVer.wordPerLine = (u8)wpl;
    HorVer.std = (HorVer.FBMode == 0) ? (u8)wpl : (u8)(wpl * 2);
    HorVer.xof = (u8)(HorVer.PanPosX & 15);
    tmp = (u32)(HorVer.PanSizeX + HorVer.xof);
    HorVer.wpl = (u8)((tmp + 15) / 16);
    shdwRegs[36] = (u16)(HorVer.std | (HorVer.wpl << 8));
    shdwChanged |= ((u64)1) << (63 - 36);

    if (fbSet) {
        setFbbRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
    }

    setVerticalRegs(HorVer.AdjustedDispPosY, HorVer.AdjustedDispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, HorVer.black);
    OSRestoreInterrupts(enabled);
}

void VIFlush(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 i;
    u64 mask;

    changed |= changeMode;
    changeMode = 0;
    regsChanged |= shdwChanged;
    while (shdwChanged != 0) {
        i = getCntlzw64(shdwChanged);
        regs[i] = shdwRegs[i];
        mask = ((u64)1) << (63 - i);
        shdwChanged &= ~mask;
    }
    s_retraceFlag = 1;
    s_flushFlag = 1;
    currBufAddr = HorVer.bufAddr;
    OSRestoreInterrupts(enabled);
}

void VISetNextFrameBuffer(void* fb) {
    BOOL enabled = OSDisableInterrupts();
    HorVer.bufAddr = (u32)fb;
    fbSet = 1;
    setFbbRegs(&HorVer, &HorVer.tfbb, &HorVer.bfbb, &HorVer.rtfbb, &HorVer.rbfbb);
    OSRestoreInterrupts(enabled);
}

void* VIGetCurrentFrameBuffer(void) {
    return (void*)currentFb;
}

void VISetBlack(BOOL black) {
    BOOL enabled = OSDisableInterrupts();
    const VITimingInfo* tm = HorVer.timing;
    HorVer.black = black;
    setVerticalRegs(HorVer.AdjustedDispPosY, HorVer.DispSizeY, tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven, black);
    OSRestoreInterrupts(enabled);
}

u32 VIGetRetraceCount(void) {
    return retraceCount;
}

u32 VIGetNextField(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 field, v, h;
    getCurrentFieldEvenOdd(&field, &v, &h);
    OSRestoreInterrupts(enabled);
    return (field ^ 1) ^ (HorVer.AdjustedDispPosY & 1);
}

u32 VIGetCurrentLine(void) {
    u32 v, h;
    u32 halfLine;
    const VITimingInfo* tm = currTiming;
    BOOL enabled = OSDisableInterrupts();
    u32 v2;

    v = __VIRegs[22] & 0x7FF;
    do {
        v2 = v;
        h = __VIRegs[23] & 0x7FF;
        v = __VIRegs[22] & 0x7FF;
    } while (v2 != v);

    halfLine = 2 * (v - 1) + (h - 1) / currTiming->hlw;
    OSRestoreInterrupts(enabled);

    if (halfLine >= tm->nhlines) {
        halfLine -= tm->nhlines;
    }
    return halfLine >> 1;
}

u32 VIGetTvFormat(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 format = getTvFormat(currTvMode);
    OSRestoreInterrupts(enabled);
    return format;
}

u32 VIGetScanMode(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 scanMode;
    if ((u32)(__VIRegs[54] & 1) == 1) {
        scanMode = 2;
    } else {
        scanMode = (((__VIRegs[1] & 4) >> 2) ? 1 : 0);
    }
    OSRestoreInterrupts(enabled);
    return scanMode;
}

u32 VIGetDTVStatus(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 status = __VIRegs[55] & 3;
    OSRestoreInterrupts(enabled);
    return status & 1;
}

static void VIGetCurrentPosition(u32 h, u32 v, s16* x, s16* y) {
    u32 halfLine = 2 * (v - 1) + (h - 1) / currTiming->hlw;
    if (HorVer.nonInter == 0) {
        const VITimingInfo* tm = currTiming;
        if (halfLine < tm->nhlines) {
            if (halfLine < (u32)(3 * tm->equ + tm->prbOdd)) {
                *y = -1;
            } else if (halfLine >= (u32)(tm->nhlines - tm->psbOdd)) {
                *y = -1;
            } else {
                *y = (s16)((halfLine - 3 * tm->equ - tm->prbOdd) & ~1);
            }
        } else {
            halfLine -= tm->nhlines;
            if (halfLine < (u32)(3 * tm->equ + tm->prbEven)) {
                *y = -1;
            } else if (halfLine >= (u32)(tm->nhlines - tm->psbEven)) {
                *y = -1;
            } else {
                *y = (s16)(((halfLine - 3 * tm->equ - tm->prbEven) & ~1) + 1);
            }
        }
    } else if (HorVer.nonInter == 1) {
        if (halfLine >= currTiming->nhlines) {
            halfLine -= currTiming->nhlines;
        }
        if (halfLine < (u32)(3 * currTiming->equ + currTiming->prbOdd)) {
            *y = -1;
        } else if (halfLine >= (u32)(currTiming->nhlines - currTiming->psbOdd)) {
            *y = -1;
        } else {
            *y = (s16)((halfLine - 3 * currTiming->equ - currTiming->prbOdd) & ~1);
        }
    } else if (HorVer.nonInter == 2) {
        const VITimingInfo* tm = currTiming;
        if (halfLine < tm->nhlines) {
            if (halfLine < (u32)(3 * tm->equ + tm->prbOdd)) {
                *y = -1;
            } else if (halfLine >= (u32)(tm->nhlines - tm->psbOdd)) {
                *y = -1;
            } else {
                *y = (s16)(halfLine - 3 * tm->equ - tm->prbOdd);
            }
        } else {
            halfLine -= tm->nhlines;
            if (halfLine < (u32)(3 * tm->equ + tm->prbEven)) {
                *y = -1;
            } else if (halfLine >= (u32)(tm->nhlines - tm->psbEven)) {
                *y = -1;
            } else {
                *y = (s16)((halfLine - 3 * tm->equ - tm->prbEven) & ~1);
            }
        }
    }
    *x = (s16)(h - 1);
}

u32 VIGetDimmingCount(void) {
    return (s_dimmingCount >= s_dimmingCountLimit) ? 0 : (s_dimmingCountLimit - s_dimmingCount);
}

BOOL VIEnableDimming(BOOL enable) {
    BOOL old = s_enableDimming;
    if (enable == TRUE && !fn_805D1890()) {
        enable = FALSE;
    }
    s_enableDimming = enable;
    return old;
}

u32 VISetTimeToDimming(u32 time) {
    u32 old = s_timeToDimming;
    u32 fmt;

    s_timeToDimming = (s32)time;
    fmt = VIGetTvFormat();
    if (fmt == 1) {
        switch (s_timeToDimming) {
        case 1:
            s_dimmingLimitInit = 30000;
            break;
        case 2:
            s_dimmingLimitInit = 45000;
            break;
        default:
            s_dimmingLimitInit = 15000;
            break;
        }
    } else {
        switch (s_timeToDimming) {
        case 1:
            s_dimmingLimitInit = 36000;
            break;
        case 2:
            s_dimmingLimitInit = 54000;
            break;
        default:
            s_dimmingLimitInit = 18000;
            break;
        }
    }
    return old;
}

BOOL __VIResetDimming(void) {
    s_dimArr[0] = 0;
    return TRUE;
}

BOOL fn_805AC010(void) {
    s_dimEnable2 = FALSE;
    return TRUE;
}

BOOL fn_805AC020(void) {
    s_dimEnable1 = FALSE;
    return TRUE;
}
