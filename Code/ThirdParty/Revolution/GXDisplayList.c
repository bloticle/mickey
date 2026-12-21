#include "gx_types.h"

typedef struct GXFifoObj {
    u8 pad[0x80];
} GXFifoObj;

typedef struct GXFifoObjPrivate {
    u8* base;       // 0x00
    u8* top;        // 0x04
    u32 size;       // 0x08
    u32 hiWatermark;// 0x0C
    u32 loWatermark;// 0x10
    void* rdPtr;    // 0x14
    void* wrPtr;    // 0x18
    s32 count;      // 0x1C
    u8 bind_cpu;    // 0x20
    u8 bind_gp;     // 0x21
} GXFifoObjPrivate;

extern void* memcpy(void* dst, const void* src, u32 n);
extern void GXFlush(void);
extern void GXResetWriteGatherPipe(void);
extern void GXGetCPUFifo(GXFifoObj* fifo);
extern void GXSetCPUFifo(GXFifoObj* fifo);
extern u8 GXGetFifoWrap(GXFifoObj* fifo);
extern u32 GXGetFifoCount(GXFifoObj* fifo);
extern void __GXSendFlushPrim(void);

static GXFifoObj DisplayListFifo;
static u8 _gx_dl_tail_pad[0x38];
static GXData SavedGXdata;
static GXFifoObj OldCPUFifo;

void GXBeginDisplayList(void* list, u32 size) {
    GXFifoObjPrivate* rDisplayListFifo = (GXFifoObjPrivate*)&DisplayListFifo;

    if (__GXData->dirtyState != 0) {
        __GXSetDirtyState();
    }

    if (__GXData->inDispList != 0) {
        memcpy(&SavedGXdata, __GXData, sizeof(GXData));
    }

    rDisplayListFifo->base = (u8*)list;
    rDisplayListFifo->top = (u8*)list + size - 4;
    rDisplayListFifo->size = size;
    rDisplayListFifo->count = 0;
    rDisplayListFifo->rdPtr = list;
    rDisplayListFifo->wrPtr = list;

    __GXData->vcdClear = 1;

    GXFlush();
    GXGetCPUFifo(&OldCPUFifo);
    GXSetCPUFifo(&DisplayListFifo);
    GXResetWriteGatherPipe();
}

u32 GXEndDisplayList(void) {
    u32 count;
    u8 wrap;
    BOOL enabled;
    u32 cpEnable;

    GXFlush();
    GXGetCPUFifo(&DisplayListFifo);
    wrap = GXGetFifoWrap(&DisplayListFifo);
    GXSetCPUFifo(&OldCPUFifo);

    if (__GXData->inDispList != 0) {
        enabled = OSDisableInterrupts();
        cpEnable = __GXData->cpEnable;
        memcpy(__GXData, &SavedGXdata, sizeof(GXData));
        __GXData->cpEnable = cpEnable;
        OSRestoreInterrupts(enabled);
    }

    __GXData->vcdClear = 0;

    if (!wrap) {
        return GXGetFifoCount(&DisplayListFifo);
    } else {
        return 0;
    }
}

void GXCallDisplayList(void* list, u32 nbytes) {
    if (__GXData->dirtyState != 0) {
        __GXSetDirtyState();
    }

    if (*(u32*)&__GXData->vNumNot == 0) {
        __GXSendFlushPrim();
    }

    GX_WRITE_U8(0x40);
    GX_WRITE_U32((u32)list);
    GX_WRITE_U32(nbytes);
}
