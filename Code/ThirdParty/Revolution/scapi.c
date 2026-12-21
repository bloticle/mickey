typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

extern BOOL SCFindByteArrayItem(void* data, u32 len, int id);
extern BOOL SCReplaceByteArrayItem(const void* data, u32 len, int id);
extern BOOL SCFindU8Item(u8* data, int id);
extern BOOL SCFindS8Item(s8* data, int id);
extern BOOL SCFindU32Item(u32* data, int id);
extern BOOL SCReplaceU8Item(u8 data, int id);
extern s8 SCGetProductArea(void);

u8 SCGetAspectRatio(void) {
    u8 item;
    if (!SCFindU8Item(&item, 1)) {
        item = 0;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

s8 SCGetDisplayOffsetH(void) {
    s8 item;
    if (!SCFindS8Item(&item, 5)) {
        item = 0;
    } else if (item < -32) {
        item = -32;
    } else if (item > 32) {
        item = 32;
    }
    return (s8)(item & ~1);
}

BOOL SCGetIdleMode(void* mode) {
    return SCFindByteArrayItem(mode, 2, 9);
}

u8 SCGetLanguage(void) {
    u8 item;
    if (!SCFindU8Item(&item, 11)) {
        if (SCGetProductArea() == 0) {
            item = 0;
        } else {
            item = 1;
        }
    } else if (item > 9) {
        item = 1;
    }
    return item;
}

u8 SCGetProgressiveMode(void) {
    u8 item;
    if (!SCFindU8Item(&item, 14)) {
        item = 0;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

u8 SCGetEuRgb60Mode(void) {
    u8 item;
    if (!SCFindU8Item(&item, 15)) {
        item = 1;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

u8 SCGetSoundMode(void) {
    u8 item;
    if (!SCFindU8Item(&item, 17)) {
        item = 1;
    } else if (item > 2) {
        item = 1;
    }
    return item;
}

u32 SCGetCounterBias(void) {
    u32 item;
    if (!SCFindU32Item(&item, 0)) {
        item = 0x0B49D800;
    }
    return item;
}

BOOL SCGetBtDeviceInfoArray(void* info) {
    return SCFindByteArrayItem(info, 0x461, 0x1C);
}

BOOL SCSetBtDeviceInfoArray(const void* info) {
    return SCReplaceByteArrayItem(info, 0x461, 0x1C);
}

BOOL SCGetBtCmpDevInfoArray(void* info) {
    return SCFindByteArrayItem(info, 0x205, 0x1D);
}

BOOL SCSetBtCmpDevInfoArray(const void* info) {
    return SCReplaceByteArrayItem(info, 0x205, 0x1D);
}

u32 SCGetBtDpdlSensibility(void) {
    u32 item;
    if (!SCFindU32Item(&item, 0x1E)) {
        item = 2;
    } else if (item < 1) {
        item = 1;
    } else if (item > 5) {
        item = 5;
    }
    return item;
}

u8 SCGetWpadMotorMode(void) {
    u8 item;
    if (!SCFindU8Item(&item, 0x20)) {
        item = 1;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

BOOL SCSetWpadMotorMode(u8 mode) {
    return SCReplaceU8Item(mode, 0x20);
}

u8 SCGetWpadSensorBarPosition(void) {
    u8 item;
    if (!SCFindU8Item(&item, 0x21)) {
        item = 0;
    } else if (item != 1) {
        item = 0;
    }
    return item;
}

u8 SCGetWpadSpeakerVolume(void) {
    u8 item;
    if (!SCFindU8Item(&item, 0x1F)) {
        item = 0x59;
    } else if (item > 0x7F) {
        item = 0x7F;
    }
    return item;
}

BOOL SCSetWpadSpeakerVolume(u8 vol) {
    return SCReplaceU8Item(vol, 0x1F);
}
