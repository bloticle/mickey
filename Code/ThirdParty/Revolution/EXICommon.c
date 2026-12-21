typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

#define EXI_WRITE 1

extern BOOL EXILock(s32 chan, u32 dev, void* unlockedHandler);
extern BOOL EXIUnlock(s32 chan);
extern BOOL EXISelect(s32 chan, u32 dev, u32 freq);
extern BOOL EXIDeselect(s32 chan);
extern BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, void* callback);
extern BOOL EXISync(s32 chan);

BOOL EXIWriteReg(s32 chan, u32 dev, u32 exiCmd, const void* reg, s32 size) {
    BOOL err = 0;
    u32 writeval;

    switch (size) {
    case 1:
        writeval = *(const u8*)reg << 24;
        break;
    case 2:
        writeval = ((*(const u16*)reg & 0xFF) << 24) | ((*(const u16*)reg & 0xFF00) << 8);
        break;
    default:
        writeval = ((*(const u32*)reg & 0xFF000000) >> 24) |
                   ((*(const u32*)reg & 0xFF0000) >> 8) |
                   ((*(const u32*)reg & 0xFF00) << 8) |
                   ((*(const u32*)reg & 0xFF) << 24);
        break;
    }

    err |= !EXILock(chan, dev, 0);
    if (err) {
        return 0;
    }

    err |= !EXISelect(chan, dev, 4);
    if (err) {
        EXIUnlock(chan);
        return 0;
    }

    err |= !EXIImm(chan, &exiCmd, sizeof(exiCmd), EXI_WRITE, 0);
    err |= !EXISync(chan);
    err |= !EXIImm(chan, &writeval, sizeof(writeval), EXI_WRITE, 0);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    err |= !EXIUnlock(chan);

    return !err;
}
