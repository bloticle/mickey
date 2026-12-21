typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef void (*EXICallback)(s32 chan, void* context);

extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int level);
extern void DCInvalidateRange(void* addr, u32 nBytes);
extern BOOL EXILock(s32 chan, u32 dev, EXICallback unlockedHandler);
extern BOOL EXIUnlock(s32 chan);
extern BOOL EXISelect(s32 chan, u32 dev, u32 freq);
extern BOOL EXIDeselect(s32 chan);
extern BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, EXICallback callback);
extern BOOL EXIImmEx(s32 chan, void* buf, s32 len, u32 type);
extern BOOL EXIDma(s32 chan, void* buf, s32 len, u32 type, EXICallback callback);
extern BOOL EXISync(s32 chan);

#define EXI_READ 0
#define EXI_WRITE 1

typedef struct OSSram {
    u16 checkSum;
    u16 checkSumInv;
    u32 ead0;
    u32 ead1;
    u32 counterBias;
    signed char displayOffsetH;
    u8 ntd;
    u8 language;
    u8 flags;
} OSSram;

typedef struct OSSramEx {
    u8 flashID[2][12];
    u32 wirelessKeyboardID;
    u16 wirelessPadID[4];
    u8 dvdErrorCode;
    u8 _padding0;
    u8 flashIDCheckSum[2];
    u16 gbs;
    u8 _padding1[2];
} OSSramEx;

typedef struct SramControlBlock {
    u8 sram[64];
    u32 offset;
    BOOL enabled;
    BOOL locked;
    BOOL sync;
    void (*callback)(void);
} SramControlBlock;

static SramControlBlock Scb __attribute__((aligned(32)));

static void WriteSramCallback(s32 chan, void* context);

static inline BOOL WriteSram(void* buffer, u32 offset, u32 size) {
    BOOL err;
    u32 cmd;

    if (!EXILock(0, 1, WriteSramCallback)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    offset <<= 6;
    cmd = 0xA0000000 | (0x100 + offset);
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, EXI_WRITE, 0);
    err |= !EXISync(0);
    err |= !EXIImmEx(0, buffer, (s32)size, EXI_WRITE);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    return !err;
}

static void WriteSramCallback(s32 chan, void* context) {
    Scb.sync = WriteSram(Scb.sram + Scb.offset, Scb.offset, 64 - Scb.offset);
    if (Scb.sync) {
        Scb.offset = 64;
    }
}

static inline BOOL ReadSram(void* buffer) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, 64);

    if (!EXILock(0, 1, 0)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = 0x20000100;
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, EXI_WRITE, 0);
    err |= !EXISync(0);
    err |= !EXIDma(0, buffer, 64, EXI_READ, 0);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    return !err;
}

static inline void* LockSram(u32 offset) {
    BOOL enabled = OSDisableInterrupts();
    if (Scb.locked != FALSE) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    Scb.enabled = enabled;
    Scb.locked = TRUE;
    return Scb.sram + offset;
}

static inline OSSram* __OSLockSram(void) {
    return (OSSram*)LockSram(0);
}

static inline OSSramEx* __OSLockSramEx(void) {
    return (OSSramEx*)LockSram(sizeof(OSSram));
}

static BOOL UnlockSram(BOOL commit, u32 offset);

static inline u16 OSGetGbsMode(void) {
    OSSramEx* sram;
    u16 mode;

    sram = __OSLockSramEx();
    mode = sram->gbs;
    UnlockSram(FALSE, sizeof(OSSram));
    return mode;
}

static inline void OSSetGbsMode(u16 mode) {
    OSSramEx* sram;

    if (((u32)mode & 0x7C00) == 0x5000U || ((u32)mode & 0xC0) == 0xC0U) {
        mode = 0;
    }

    sram = __OSLockSramEx();
    if (mode == sram->gbs) {
        UnlockSram(FALSE, sizeof(OSSram));
    } else {
        sram->gbs = mode;
        UnlockSram(TRUE, sizeof(OSSram));
    }
}

void __OSInitSram(void) {
    Scb.locked = Scb.enabled = FALSE;
    Scb.sync = ReadSram(Scb.sram);
    Scb.offset = 64;

    OSSetGbsMode(OSGetGbsMode());
}

static BOOL UnlockSram(BOOL commit, u32 offset) {
    u16* p;

    if (commit) {
        if (offset == 0) {
            OSSram* sram = (OSSram*)Scb.sram;
            if ((sram->flags & 0x3U) > 2) {
                sram->flags &= ~0x3U;
            }
            sram->checkSum = sram->checkSumInv = 0;
            for (p = (u16*)&sram->counterBias; (u8*)p < Scb.sram + sizeof(OSSram); p++) {
                sram->checkSum = sram->checkSum + *p;
                sram->checkSumInv = sram->checkSumInv + ~*p;
            }
        }
        if (offset < Scb.offset) {
            Scb.offset = offset;
        }
        if (Scb.offset <= 20) {
            OSSramEx* sramEx = (OSSramEx*)(Scb.sram + sizeof(OSSram));
            if ((sramEx->gbs & 0x7C00) == 0x5000U || (sramEx->gbs & 0xC0) == 0xC0U) {
                sramEx->gbs = 0;
            }
        }
        Scb.sync = WriteSram(Scb.sram + Scb.offset, Scb.offset, 64 - Scb.offset);
        if (Scb.sync) {
            Scb.offset = 64;
        }
    }
    Scb.locked = FALSE;
    OSRestoreInterrupts(Scb.enabled);
    return Scb.sync;
}

BOOL __OSSyncSram(void) {
    return Scb.sync;
}

BOOL __OSReadROM(void* buffer, s32 length, s32 offset) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, (u32)length);

    if (!EXILock(0, 1, 0)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = (u32)offset << 6;
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, EXI_WRITE, 0);
    err |= !EXISync(0);
    err |= !EXIDma(0, buffer, length, EXI_READ, 0);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    return !err;
}

u16 OSGetWirelessID(s32 chan) {
    OSSramEx* sram;
    u16 id;

    sram = __OSLockSramEx();
    id = sram->wirelessPadID[chan];
    UnlockSram(FALSE, sizeof(OSSram));
    return id;
}

void OSSetWirelessID(s32 chan, u16 id) {
    OSSramEx* sram;

    sram = __OSLockSramEx();
    if (sram->wirelessPadID[chan] != id) {
        sram->wirelessPadID[chan] = id;
        UnlockSram(TRUE, sizeof(OSSram));
    } else {
        UnlockSram(FALSE, sizeof(OSSram));
    }
}

static inline BOOL GetRTCFlags(u32* flags) {
    BOOL err;
    u32 cmd;

    if (!EXILock(0, 1, 0)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = 0x21000800;
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, EXI_WRITE, 0);
    err |= !EXISync(0);
    err |= !EXIImm(0, &cmd, 4, EXI_READ, 0);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    *flags = cmd;
    return !err;
}

BOOL __OSGetRTCFlags(u32* flags) {
    return GetRTCFlags(flags);
}

static inline BOOL ClearRTCFlags(void) {
    BOOL err;
    u32 data = 0;
    u32 cmd;

    if (!EXILock(0, 1, 0)) {
        return FALSE;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }

    cmd = 0xA1000800;
    err = FALSE;
    err |= !EXIImm(0, &cmd, 4, EXI_WRITE, 0);
    err |= !EXISync(0);
    err |= !EXIImm(0, &data, 4, EXI_WRITE, 0);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    return !err;
}

BOOL __OSClearRTCFlags(void) {
    return ClearRTCFlags();
}
