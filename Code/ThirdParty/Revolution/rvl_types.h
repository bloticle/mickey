#ifndef RVL_TYPES_H
#define RVL_TYPES_H

#ifndef NULL
#define NULL ((void*)0)
#endif

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef int BOOL;
typedef s64 OSTime;
typedef u32 OSTick;
typedef s16 __OSInterrupt;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef struct OSContext OSContext;
typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSAlarm OSAlarm;
typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, OSContext* context);

/* Core Revolution OS API declarations (shared across SDK TUs). */
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
__OSInterruptHandler __OSGetInterruptHandler(__OSInterrupt interrupt);
u32 __OSMaskInterrupts(u32 mask);
u32 __OSUnmaskInterrupts(u32 mask);
void OSClearContext(OSContext* context);
void OSSetCurrentContext(OSContext* context);
OSTime OSGetTime(void);
OSTick OSGetTick(void);
void* OSGetArenaHi(void);
void DCFlushRange(void* addr, u32 nBytes);
void OSReport(const char* msg, ...);
void OSPanic(const char* file, int line, const char* msg, ...);
void OSRegisterVersion(const char* version);
void OSInitThreadQueue(OSThreadQueue* queue);
void OSSleepThread(OSThreadQueue* queue);
void OSWakeupThread(OSThreadQueue* queue);
void OSFatal(GXColor fg, GXColor bg, const char* msg);
void OSSetFontEncode(u16 encode);

extern BOOL __OSInIPL;

#endif /* RVL_TYPES_H */
