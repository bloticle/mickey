#include "gx_types.h"

extern vu16* __peReg;
extern vu16* __cpReg;

static GXDrawSyncCallback TokenCB;
static GXDrawDoneCallback DrawDoneCB;
static volatile u8 DrawDone;
static OSThreadQueue FinishQueue;

#define GX_SET_PE_REG(offset, val) (__peReg[(offset)] = (val))
#define GX_GET_PE_REG(offset)      (__peReg[(offset)])
#define GX_GET_CP_REG(offset)      (__cpReg[(offset)])
#define GX_SET_PI_REG(offset, val) (((volatile u32*)0xCC003000)[(offset)] = (val))

static inline u32 __GXReadCP32(void) {
    u32 h0, h1, l;
    h1 = GX_GET_CP_REG(0x27);
    do {
        h0 = h1;
        l = GX_GET_CP_REG(0x28);
        h1 = GX_GET_CP_REG(0x27);
    } while (h1 != h0);
    return (h1 << 16) | l;
}

static inline void __GXAbortWait(s32 clocks) {
    s64 time0, time1;
    time0 = OSGetTime();
    do {
        time1 = OSGetTime();
    } while ((time1 - time0) <= clocks / 4);
}

static inline void __GXAbortWaitPECopyDone(void) {
    u32 peCnt0, peCnt1;
    peCnt0 = __GXReadCP32();
    do {
        peCnt1 = peCnt0;
        __GXAbortWait(32);
        peCnt0 = __GXReadCP32();
    } while (peCnt0 != peCnt1);
}

void GXSetMisc(s32 token, u32 val) {
    switch (token) {
    case 1:
        __GXData->vNum = (u16)val;
        __GXData->vNumNot = (u16)!__GXData->vNum;
        __GXData->bpSentNot = 1;
        if (__GXData->vNum != 0) {
            __GXData->dirtyState |= 8;
        }
        break;
    case 2:
        __GXData->inDispList = (u8)(val != 0);
        break;
    case 3:
        __GXData->dlSaveContext = (u8)(val != 0);
        break;
    default:
        break;
    }
}

void GXFlush(void) {
    if (__GXData->dirtyState != 0) {
        __GXSetDirtyState();
    }
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    PPCSync();
}

void GXResetWriteGatherPipe(void) {
    while (PPCMfhid2() & 1) {
    }
    PPCMtwpar(0x0C008000);
}

void __GXAbort(void) {
    if (__GXData->dlSaveContext && __GXIsGPFifoReady()) {
        __GXAbortWaitPECopyDone();
    }
    GX_SET_PI_REG(6, 1);
    __GXAbortWait(200);
    GX_SET_PI_REG(6, 0);
    __GXAbortWait(20);
}

void GXAbortFrame(void) {
    if (__GXData->dlSaveContext && __GXIsGPFifoReady()) {
        __GXAbortWaitPECopyDone();
    }
    GX_SET_PI_REG(6, 1);
    __GXAbortWait(200);
    GX_SET_PI_REG(6, 0);
    __GXAbortWait(20);
    if (__GXIsGPFifoReady()) {
        __GXCleanGPFifo();
        __GXInitRevisionBits();
        __GXData->dirtyState = 0;
        GXFlush();
    }
}

void GXSetDrawSync(u16 token) {
    BOOL enabled;
    u32 reg;

    enabled = OSDisableInterrupts();
    reg = ((u32)token | 0x48000000);
    GX_WRITE_RAS_REG(reg);
    SET_REG_FIELD(reg, 16, 0, token);
    SET_REG_FIELD(reg, 8, 24, 0x47);
    GX_WRITE_RAS_REG(reg);
    GXFlush();
    OSRestoreInterrupts(enabled);
    __GXData->bpSentNot = 0;
}

u16 GXReadDrawSync(void) {
    return GX_GET_PE_REG(7);
}

static inline void __GXSetDrawDone_inline(void) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    GX_WRITE_RAS_REG(0x45000002);
    GXFlush();
    DrawDone = 0;
    OSRestoreInterrupts(enabled);
}

static inline void __GXWaitDrawDone_inline(void) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    while (!DrawDone) {
        OSSleepThread(&FinishQueue);
    }
    OSRestoreInterrupts(enabled);
}

void GXDrawDone(void) {
    __GXSetDrawDone_inline();
    __GXData->bpSentNot = 0;
    __GXWaitDrawDone_inline();
}

void GXPixModeSync(void) {
    GX_WRITE_RAS_REG(__GXData->peCtrl);
    __GXData->bpSentNot = 0;
}

void GXPokeAlphaMode(u32 func, u8 threshold) {
    u32 reg;
    reg = ((u32)func << 8) | threshold;
    GX_SET_PE_REG(3, (u16)reg);
}

void GXPokeAlphaRead(u32 mode) {
    u32 reg = 0;
    SET_REG_FIELD(reg, 2, 0, mode);
    SET_REG_FIELD(reg, 1, 2, 1);
    GX_SET_PE_REG(4, (u16)reg);
}

void GXPokeAlphaUpdate(BOOL update_enable) {
    u32 reg;
    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(reg, 1, 4, update_enable);
    GX_SET_PE_REG(1, (u16)reg);
}

void GXPokeBlendMode(s32 type, u32 src_factor, u32 dst_factor, u32 op) {
    u32 reg;
    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(reg, 1, 0, (type == 1 || type == 3));
    SET_REG_FIELD(reg, 1, 11, (type == 3));
    SET_REG_FIELD(reg, 1, 1, (type == 2));
    SET_REG_FIELD(reg, 4, 12, op);
    SET_REG_FIELD(reg, 3, 8, src_factor);
    SET_REG_FIELD(reg, 3, 5, dst_factor);
    SET_REG_FIELD(reg, 8, 24, 0x41);
    GX_SET_PE_REG(1, (u16)reg);
}

void GXPokeColorUpdate(BOOL update_enable) {
    u32 reg;
    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(reg, 1, 3, update_enable);
    GX_SET_PE_REG(1, (u16)reg);
}

void GXPokeDstAlpha(BOOL enable, u8 alpha) {
    u32 reg = 0;
    SET_REG_FIELD(reg, 8, 0, alpha);
    SET_REG_FIELD(reg, 1, 8, enable);
    GX_SET_PE_REG(2, (u16)reg);
}

void GXPokeDither(BOOL dither) {
    u32 reg;
    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(reg, 1, 2, dither);
    GX_SET_PE_REG(1, (u16)reg);
}

void GXPokeZMode(BOOL compare_enable, u32 func, BOOL update_enable) {
    u32 reg = 0;
    SET_REG_FIELD(reg, 1, 0, compare_enable);
    SET_REG_FIELD(reg, 3, 1, func);
    SET_REG_FIELD(reg, 1, 4, update_enable);
    GX_SET_PE_REG(0, (u16)reg);
}

GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback cb) {
    GXDrawSyncCallback oldcb;
    BOOL enabled;

    oldcb = TokenCB;
    enabled = OSDisableInterrupts();
    TokenCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

static void GXTokenInterruptHandler(s16 interrupt, OSContext* context) {
    u16 token;
    OSContext exceptionContext;
    u32 reg;

    token = GX_GET_PE_REG(7);
    if (TokenCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        TokenCB(token);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }

    reg = GX_GET_PE_REG(5);
    reg |= 4;
    GX_SET_PE_REG(5, (u16)reg);
}

GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback cb) {
    GXDrawDoneCallback oldcb;
    BOOL enabled;

    oldcb = DrawDoneCB;
    enabled = OSDisableInterrupts();
    DrawDoneCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

static void GXFinishInterruptHandler(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    u32 reg;

    reg = GX_GET_PE_REG(5);
    reg |= 8;
    GX_SET_PE_REG(5, (u16)reg);

    DrawDone = 1;

    if (DrawDoneCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        DrawDoneCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }

    OSWakeupThread(&FinishQueue);
}

void __GXPEInit(void) {
    u32 reg;

    __OSSetInterruptHandler(0x12, GXTokenInterruptHandler);
    __OSSetInterruptHandler(0x13, GXFinishInterruptHandler);
    OSInitThreadQueue(&FinishQueue);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);

    reg = GX_GET_PE_REG(5);
    reg |= 0x0F;
    GX_SET_PE_REG(5, (u16)reg);
}
