typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

#define EXI_READ  0
#define EXI_WRITE 1
#define EXI_FREQ_1M 0

static s32 Chan;
static u32 Dev;
static u32 Enabled;
static u32 BarnacleEnabled;

extern BOOL EXIAttach(s32 chan, void* extHandler);
extern BOOL EXIDetach(s32 chan);
extern BOOL EXILock(s32 chan, u32 dev, void* unlockedHandler);
extern BOOL EXIUnlock(s32 chan);
extern BOOL EXISelect(s32 chan, u32 dev, u32 freq);
extern BOOL EXIDeselect(s32 chan);
extern BOOL EXIImm(s32 chan, void* buf, s32 len, u32 type, void* callback);
extern BOOL EXISync(s32 chan);
extern BOOL EXIGetID(s32 chan, u32 dev, u32* id);

#define EXI_MAGIC 0xA5FF005A

static BOOL ProbeBarnacle(s32 chan, u32 dev, u32* revision) {
    BOOL err;
    u32 cmd;

    if (chan != 2 && dev == 0 && !EXIAttach(chan, 0)) {
        return 0;
    }

    err = !EXILock(chan, dev, 0);
    if (!err) {
        err = !EXISelect(chan, dev, EXI_FREQ_1M);
        if (!err) {
            cmd = 0x20011300;
            err = 0;
            err |= !EXIImm(chan, &cmd, sizeof(cmd), EXI_WRITE, 0);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, revision, sizeof(*revision), EXI_READ, 0);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }

    if (chan != 2 && dev == 0) {
        EXIDetach(chan);
    }

    if (err) {
        return 0;
    }
    return (*revision != 0xFFFFFFFF) ? 1 : 0;
}

void __OSEnableBarnacle(s32 chan, u32 dev) {
    u32 id;

    if (EXIGetID(chan, dev, &id)) {
        switch (id) {
        case 0xFFFFFFFF:
        case 0x80000004:
        case 0x80000008:
        case 0x80000010:
        case 0x80000020:
        case 0x00000004:
        case 0x00000008:
        case 0x00000010:
        case 0x00000020:
        case 0x01010000:
        case 0x01020000:
        case 0x02020000:
        case 0x03010000:
        case 0x04020100:
        case 0x04020200:
        case 0x04020300:
        case 0x04040404:
        case 0x04060000:
        case 0x04120000:
        case 0x04130000:
        case 0x04220000:
            break;
        default:
            if (ProbeBarnacle(chan, dev, &id)) {
                Chan = chan;
                Dev = dev;
                Enabled = EXI_MAGIC;
                BarnacleEnabled = EXI_MAGIC;
            }
            break;
        }
    }
}
