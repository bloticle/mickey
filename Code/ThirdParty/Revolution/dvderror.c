#define NULL ((void*)0)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef unsigned long long u64;
typedef signed long s32;
typedef signed long long s64;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef void (*NANDCallback)(s32 result, void* block);
typedef void (*DVDErrorCallback)(s32 result, void* block);

typedef struct NANDFileInfo {
    u8 _pad[0x8C];
} NANDFileInfo;

typedef struct NANDCommandBlock {
    u8 _pad[0xD4];
} NANDCommandBlock;

typedef struct DVDErrorInfo {
    char gameName[4];
    u8 diskNumber;
    u8 gameVersion;
    u8 padding[2];
    u32 error;
    u32 dateTime;
    u32 status;
    u32 cover;
    u32 nextOffset;
    struct {
        u32 command;
        u32 param1;
        u32 param2;
        u32 intType;
        u32 tick;
    } lastError[5];
} DVDErrorInfo;

extern s32 NANDPrivateCloseAsync(NANDFileInfo* info, NANDCallback callback, NANDCommandBlock* block);
extern s32 NANDPrivateOpenAsync(const char* path, NANDFileInfo* info, u8 accType, NANDCallback callback, NANDCommandBlock* block);
extern s32 NANDPrivateWriteAsync(NANDFileInfo* info, const void* buf, u32 length, NANDCallback callback, NANDCommandBlock* block);
extern s32 NANDPrivateReadAsync(NANDFileInfo* info, void* buf, u32 length, NANDCallback callback, NANDCommandBlock* block);
extern s32 NANDPrivateSeekAsync(NANDFileInfo* info, s32 offset, s32 whence, NANDCallback callback, NANDCommandBlock* block);
extern s32 NANDPrivateCreateAsync(const char* path, u8 perm, u8 attr, NANDCallback callback, NANDCommandBlock* block);
extern s32 NANDPrivateCreateDirAsync(const char* path, u8 perm, u8 attr, NANDCallback callback, NANDCommandBlock* block);

extern void DCFlushRange(void* addr, u32 nBytes);
extern s64 OSGetTime(void);

extern BOOL DVDLowGetCoverRegister(void (*callback)(u32 intType));
extern BOOL DVDLowGetStatusRegister(void (*callback)(u32 intType));
extern u32 DVDLowGetStatus(void);
extern u32 DVDLowGetCover(void);

static char filepath[] = "/shared2/test2/dvderror.dat";
static char dirpath[] = "/shared2/test2";

static NANDFileInfo g_fileInfo;
static NANDCommandBlock g_commandBlock;
DVDErrorInfo __ErrorInfo;
#define g_errorInfo __ErrorInfo
static DVDErrorInfo g_nextErrorInfo;
static DVDErrorCallback Callback;
static u32 g_nextOffset;
static BOOL g_bFirst;

#define SIZE_ERRORINFO 0x80

static void cbForNandClose(s32 result, void* block) {
    (void)block;
    if (Callback) {
        Callback((result == 0) ? 1 : 2, NULL);
    }
}

static void cbForNandWriteError(s32 result, void* block) {
    (void)result;
    (void)block;
    if (NANDPrivateCloseAsync(&g_fileInfo, cbForNandClose, &g_commandBlock) != 0) {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForNandSeek2(s32 result, void* block) {
    (void)block;
    if (result == (g_nextOffset + 1) * SIZE_ERRORINFO) {
        if (g_nextOffset == 0) {
            g_errorInfo.nextOffset = (g_nextOffset + 1) % 7;
        }
        DCFlushRange(&g_errorInfo, SIZE_ERRORINFO);
        if (NANDPrivateWriteAsync(&g_fileInfo, &g_errorInfo, SIZE_ERRORINFO,
                                  cbForNandWriteError, &g_commandBlock) != 0) {
            if (NANDPrivateCloseAsync(&g_fileInfo, cbForNandClose, &g_commandBlock) != 0) {
                if (Callback) {
                    Callback(2, NULL);
                }
            }
        }
    } else {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForNandWriteHeaderDone(s32 result, void* block) {
    (void)block;
    if (result == (u32)SIZE_ERRORINFO) {
        if (NANDPrivateSeekAsync(&g_fileInfo, (s32)((g_nextOffset + 1) * SIZE_ERRORINFO), 0,
                                 cbForNandSeek2, &g_commandBlock) != 0) {
            u32 off = (g_nextOffset + 1) * SIZE_ERRORINFO;
            if (off + 0x10000 == 0xFFFF) {
                if (g_nextOffset == 0) {
                    g_errorInfo.nextOffset = (g_nextOffset + 1) % 7;
                }
                DCFlushRange(&g_errorInfo, SIZE_ERRORINFO);
                if (NANDPrivateWriteAsync(&g_fileInfo, &g_errorInfo, SIZE_ERRORINFO,
                                          cbForNandWriteError, &g_commandBlock) != 0) {
                    if (NANDPrivateCloseAsync(&g_fileInfo, cbForNandClose, &g_commandBlock) != 0) {
                        if (Callback) {
                            Callback(2, NULL);
                        }
                    }
                }
            } else {
                if (Callback) {
                    Callback(2, NULL);
                }
            }
        }
    } else {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForNandRead(s32 result, void* block) {
    (void)block;
    if ((u32)result == SIZE_ERRORINFO) {
        g_nextErrorInfo.nextOffset = (g_nextErrorInfo.nextOffset + 1) % 7;
        if (NANDPrivateWriteAsync(&g_fileInfo, &g_nextErrorInfo, SIZE_ERRORINFO,
                                  cbForNandWriteHeaderDone, &g_commandBlock) != 0) {
            if (Callback) {
                Callback(2, NULL);
            }
        }
    } else {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForNandSeekForRead(s32 result, void* block) {
    (void)block;
    if ((u32)result == SIZE_ERRORINFO) {
        g_nextOffset = g_nextErrorInfo.nextOffset;
        if (NANDPrivateSeekAsync(&g_fileInfo, SIZE_ERRORINFO, 0,
                                 cbForNandRead, &g_commandBlock) != 0) {
            if (Callback) {
                Callback(2, NULL);
            }
        }
    } else {
        g_errorInfo.nextOffset = 1;
        if (NANDPrivateWriteAsync(&g_fileInfo, &g_errorInfo, SIZE_ERRORINFO,
                                  cbForNandWriteError, &g_commandBlock) != 0) {
            if (NANDPrivateCloseAsync(&g_fileInfo, cbForNandClose, &g_commandBlock) != 0) {
                if (Callback) {
                    Callback(2, NULL);
                }
            }
        }
    }
}

static void cbForNandWriteHeader(s32 result, void* block) {
    (void)block;
    if (result == 0) {
        g_nextOffset = 0;
        g_errorInfo.nextOffset = 1;
        if (NANDPrivateWriteAsync(&g_fileInfo, &g_nextErrorInfo, SIZE_ERRORINFO,
                                  cbForNandWriteHeaderDone, &g_commandBlock) != 0) {
            if (Callback) {
                Callback(2, NULL);
            }
        }
    } else {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForNandReadAfterSeek(s32 result, void* block) {
    (void)block;
    if ((u32)result == SIZE_ERRORINFO) {
        if (NANDPrivateReadAsync(&g_fileInfo, &g_nextErrorInfo, SIZE_ERRORINFO,
                                 cbForNandSeekForRead, &g_commandBlock) != 0) {
            g_errorInfo.nextOffset = 1;
            if (NANDPrivateWriteAsync(&g_fileInfo, &g_errorInfo, SIZE_ERRORINFO,
                                      cbForNandWriteError, &g_commandBlock) != 0) {
                if (NANDPrivateCloseAsync(&g_fileInfo, cbForNandClose, &g_commandBlock) != 0) {
                    if (Callback) {
                        Callback(2, NULL);
                    }
                }
            }
        }
    } else {
        if (NANDPrivateSeekAsync(&g_fileInfo, 0, 0, cbForNandWriteHeader, &g_commandBlock) != 0) {
            if (Callback) {
                Callback(2, NULL);
            }
        }
    }
}

static void cbForNandOpen(s32 result, void* block) {
    (void)block;
    if (result == 0) {
        if (g_bFirst) {
            if (NANDPrivateSeekAsync(&g_fileInfo, SIZE_ERRORINFO, 0,
                                     cbForNandReadAfterSeek, &g_commandBlock) != 0) {
                if (NANDPrivateSeekAsync(&g_fileInfo, 0, 0, cbForNandWriteHeader, &g_commandBlock) != 0) {
                    if (Callback) {
                        Callback(2, NULL);
                    }
                }
            }
        } else {
            g_nextOffset = 0;
            g_errorInfo.nextOffset = 1;
            if (NANDPrivateWriteAsync(&g_fileInfo, &g_nextErrorInfo, SIZE_ERRORINFO,
                                      cbForNandWriteHeaderDone, &g_commandBlock) != 0) {
                if (Callback) {
                    Callback(2, NULL);
                }
            }
        }
    } else {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForNandCreate(s32 result, void* block) {
    (void)block;
    if (result == 0 || result == -6) {
        if (result == -6) {
            g_bFirst = TRUE;
        }
        if (NANDPrivateOpenAsync(filepath, &g_fileInfo, 3, cbForNandOpen, &g_commandBlock) != 0) {
            if (Callback) {
                Callback(2, NULL);
            }
        }
    } else {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForNandCreateDir(s32 result, void* block) {
    (void)block;
    if (result == 0 || result == -6) {
        if (NANDPrivateCreateAsync(filepath, 0x3F, 0, cbForNandCreate, &g_commandBlock) != 0) {
            if (Callback) {
                Callback(2, NULL);
            }
        }
    } else {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForGetCover(u32 intType) {
    if (intType == 1) {
        g_errorInfo.cover = DVDLowGetCover();
    } else {
        g_errorInfo.cover = (u32)-1;
    }
    if (NANDPrivateCreateDirAsync(dirpath, 0x3F, 0, cbForNandCreateDir, &g_commandBlock) != 0) {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

static void cbForGetStatus(u32 intType) {
    if (intType == 1) {
        g_errorInfo.status = DVDLowGetStatus();
    } else {
        g_errorInfo.status = (u32)-1;
    }
    if (!DVDLowGetCoverRegister(cbForGetCover)) {
        if (Callback) {
            Callback(2, NULL);
        }
    }
}

void __DVDStoreErrorCode(u32 error, DVDErrorCallback callback) {
    g_errorInfo.error = error;
    g_errorInfo.dateTime = (u32)(OSGetTime() / (s64)(*(u32*)0x800000F8 >> 2));
    Callback = callback;
    DVDLowGetStatusRegister(cbForGetStatus);
}
