#ifndef GX_TYPES_H
#define GX_TYPES_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;
typedef float f32;
typedef double f64;
typedef int BOOL;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#ifndef NULL
#define NULL ((void*)0)
#endif

typedef struct OSContext {
    u8 pad[0x2C8];
} OSContext;

typedef struct OSThreadQueue {
    void* head;
    void* tail;
} OSThreadQueue;

typedef void (*GXDrawSyncCallback)(u16 token);
typedef void (*GXDrawDoneCallback)(void);
typedef void (*__OSInterruptHandler)(s16 interrupt, OSContext* context);

extern s64 OSGetTime(void);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSClearContext(OSContext* context);
extern void OSSetCurrentContext(OSContext* context);
extern void OSInitThreadQueue(OSThreadQueue* queue);
extern void OSSleepThread(OSThreadQueue* queue);
extern void OSWakeupThread(OSThreadQueue* queue);
extern __OSInterruptHandler __OSSetInterruptHandler(s16 interrupt, __OSInterruptHandler handler);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern void PPCSync(void);
extern u32 PPCMfhid2(void);
extern void PPCMtwpar(u32 val);

extern void __GXSetDirtyState(void);
extern void __GXInitRevisionBits(void);
extern u8 __GXIsGPFifoReady(void);
extern void __GXCleanGPFifo(void);

#define GX_FIFO_OBJ_PTR ((volatile void*)0xCC008000)

typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    u64 u64;
    s8 s8;
    s16 s16;
    s32 s32;
    s64 s64;
    f32 f32;
    f64 f64;
} PPCWGPipe;

#define GXWGFifo (*((volatile PPCWGPipe*)0xCC008000))

#define GX_WRITE_U8(ub)     GXWGFifo.u8 = (u8)(ub)
#define GX_WRITE_U16(us)    GXWGFifo.u16 = (u16)(us)
#define GX_WRITE_U32(ui)    GXWGFifo.u32 = (u32)(ui)
#define GX_WRITE_F32(f)     GXWGFifo.f32 = (f32)(f)

#define GX_WRITE_RAS_REG(value) \
    do {                        \
        GX_WRITE_U8(0x61);      \
        GX_WRITE_U32((value));  \
    } while (0)

#define GX_WRITE_XF_REG(addr, value) \
    do {                             \
        GX_WRITE_U8(0x10);           \
        GX_WRITE_U32(0x1000 + (addr)); \
        GX_WRITE_U32((value));       \
    } while (0)

#define SET_REG_FIELD(reg, size, shift, val) \
    do {                                     \
        (reg) = (u32)__rlwimi((reg), (u32)(val), (shift), (32 - (shift) - (size)), (31 - (shift))); \
    } while (0)

#define GX_BITFIELD_SET(field, pos, size, value) \
    ((field) = __rlwimi((field), (value), (31 - (pos) - (size) + 1), (pos), ((pos) + (size) - 1)))

typedef struct GXData {
    u16 vNumNot;         // 0x000
    u16 bpSentNot;       // 0x002
    u16 vNum;            // 0x004
    u16 vLim;            // 0x006
    u32 cpEnable;        // 0x008
    u32 cpStatus;        // 0x00C
    u32 cpClr;           // 0x010
    u32 vcdLo;           // 0x014
    u32 vcdHi;           // 0x018
    u32 vatA[8];         // 0x01C
    u32 vatB[8];         // 0x03C
    u32 vatC[8];         // 0x05C
    u32 lpSize;          // 0x07C
    u32 matIdxA;         // 0x080
    u32 matIdxB;         // 0x084
    u32 indexBase[4];    // 0x088
    u32 indexStride[4];  // 0x098
    u32 ambColor[2];     // 0x0A8
    u32 matColor[2];     // 0x0B0
    u32 chanCtrl[4];     // 0x0B8
    u32 texGenCtrl[8];   // 0x0C8
    u32 dualTexGenCtrl[8]; // 0x0E8
    u32 suTs0[8];        // 0x108
    u32 suTs1[8];        // 0x128
    u32 suScis0;         // 0x148
    u32 suScis1;         // 0x14C
    u32 tref[8];         // 0x150
    u32 iref;            // 0x170
    u32 bpMask;          // 0x174
    u32 IndTexScale0;    // 0x178
    u32 IndTexScale1;    // 0x17C
    u32 tevc[16];        // 0x180
    u32 teva[16];        // 0x1C0
    u32 tevKsel[8];      // 0x200
    u32 cmode0;          // 0x220
    u32 cmode1;          // 0x224
    u32 zmode;           // 0x228
    u32 peCtrl;          // 0x22C
    u32 cpDispSrc;       // 0x230
    u32 cpDispSize;      // 0x234
    u32 cpDispStride;    // 0x238
    u32 cpDisp;          // 0x23C
    u32 cpTexSrc;        // 0x240
    u32 cpTexSize;       // 0x244
    u32 cpTexStride;     // 0x248
    u32 cpTex;           // 0x24C
    u8 cpTexZ;           // 0x250
    u8 pad0[3];
    u32 genMode;         // 0x254
    u32 tImage0[8];      // 0x258
    u32 tMode0[8];       // 0x278
    u32 tMode1[8];       // 0x298
    u32 tlut[8];         // 0x2B8
    u8 pad1[0x250];      // 0x2D8..0x527
    u32 projType;        // 0x528
    f32 projMtx[6];      // 0x52C
    f32 vpLeft;          // 0x544
    f32 vpTop;           // 0x548
    f32 vpWd;            // 0x54C
    f32 vpHt;            // 0x550
    f32 vpNearz;         // 0x554
    f32 vpFarz;          // 0x558
    f32 zOffset;         // 0x55C
    f32 zScale;          // 0x560
    u8 pad1b[0x40];      // 0x564..0x5A3
    u32 texmapId[16];    // 0x5A4
    u32 tcsManEnab;      // 0x5E4
    u32 tevTcEnab;       // 0x5E8
    u8 pad1c[0xC];       // 0x5EC..0x5F7
    u8 vcdClear;         // 0x5F8
    u8 inDispList;       // 0x5F9
    u8 dlSaveContext;    // 0x5FA
    u8 pad2;             // 0x5FB
    u32 dirtyState;      // 0x5FC
} GXData;

extern GXData* const __GXData;

#endif
