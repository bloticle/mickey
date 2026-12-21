typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef int BOOL;

#define TRUE 1
#define FALSE 0

typedef s32 ISFSFileDescriptor;
typedef void (*ISFSCallback)(s32 result, void* ctxt);

typedef struct NANDFileInfo {
    s32 fileDescriptor;
    s32 origFd;
    char origPath[64];
    char tmpPath[64];
    u8 accType;
    u8 stage;
    u8 mark;
} NANDFileInfo;

typedef struct NANDCommandBlock NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock* block);
struct NANDCommandBlock {
    void* userData;
    NANDCallback callback;
    NANDFileInfo* fileInfo;
    void* bytes;
    u32 inodes;
    void* status;
    u32 ownerId;
    u16 groupId;
    u32 attr;
    u32 ownerAcc;
    u32 groupAcc;
    u32 othersAcc;
    u32 num;
    char absPath[64];
    u32* length;
    u32* pos;
    int state;
    void* copyBuf;
    u32 bufLength;
    u8* type;
    u32 uniqNo;
    u32 reqBlocks;
    u32 reqInodes;
    u32* answer;
    u32 homeBlocks;
    u32 homeInodes;
    u32 userBlocks;
    u32 userInodes;
    u32 workBlocks;
    u32 workInodes;
    const char** dir;
    BOOL simpleFlag;
};

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSReport(const char* msg, ...);
extern int sprintf(char* s, const char* fmt, ...);

extern BOOL nandIsInitialized(void);
extern void nandGenerateAbsPath(char* abs, const char* path);
extern BOOL nandIsPrivatePath(const char* path);
extern void nandGetRelativeName(char* name, const char* path);
extern void nandGetParentDirectory(char* parent, const char* path);
extern s32 nandConvertErrorCode(s32 err);

extern s32 ISFS_CreateDir(const char* dname, u32 attributes, u32 owner_perm, u32 group_perm, u32 other_perm);
extern s32 ISFS_CreateDirAsync(const char* dname, u32 attributes, u32 owner_perm, u32 group_perm, u32 other_perm, ISFSCallback cb, void* ctxt);
extern s32 ISFS_GetAttr(const char* filepath, u32* uid, u16* gid, u32* attr, u32* owner_perm, u32* group_perm, u32* other_perm);
extern s32 ISFS_GetAttrAsync(const char* filepath, u32* uid, u16* gid, u32* attr, u32* owner_perm, u32* group_perm, u32* other_perm, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Delete(const char* filepath);
extern s32 ISFS_DeleteAsync(const char* filepath, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Rename(const char* filepathOld, const char* filepathNew);
extern s32 ISFS_RenameAsync(const char* filepathOld, const char* filepathNew, ISFSCallback cb, void* ctxt);
extern s32 ISFS_CreateFile(const char* filepath, u32 attributes, u32 owner_perm, u32 group_perm, u32 other_perm);
extern s32 ISFS_CreateFileAsync(const char* filepath, u32 attributes, u32 owner_perm, u32 group_perm, u32 other_perm, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Open(const char* filepath, u32 access);
extern s32 ISFS_OpenAsync(const char* filepath, u32 access, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Seek(ISFSFileDescriptor fd, s32 offset, s32 whence);
extern s32 ISFS_SeekAsync(ISFSFileDescriptor fd, s32 offset, s32 whence, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Read(ISFSFileDescriptor fd, void* buffer, u32 length);
extern s32 ISFS_ReadAsync(ISFSFileDescriptor fd, void* buffer, u32 length, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Write(ISFSFileDescriptor fd, const void* buffer, u32 length);
extern s32 ISFS_WriteAsync(ISFSFileDescriptor fd, const void* buffer, u32 length, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Close(ISFSFileDescriptor fd);
extern s32 ISFS_CloseAsync(ISFSFileDescriptor fd, ISFSCallback cb, void* ctxt);

static u32 s_uniqNo;

static void nandOpenCallback(s32 result, void* ctxt);
static void nandCloseCallback(s32 result, void* ctxt);
static void nandSafeOpenCallback(s32 result, void* ctxt);
static void nandSafeCloseCallback(s32 result, void* ctxt);
static void nandReadOpenCallback(s32 result, void* ctxt);
static void nandReadCloseCallback(s32 result, void* ctxt);
static void nandCloseCallback2(s32 result, void* ctxt);
static void nandSafeCloseCallback2(s32 result, void* ctxt);
static s32 nandSafeOpen(const char* path, NANDFileInfo* info, u8 accType, void* buf, u32 length, BOOL privilege_flag, BOOL simple_flag);
static s32 nandSafeClose(NANDFileInfo* info, BOOL simple_flag);
static s32 nandSafeOpenAsync(const char* path, NANDFileInfo* info, u8 accType, void* buf, u32 length, NANDCallback cb, NANDCommandBlock* block, BOOL privilege_flag, BOOL simple_flag);
static s32 nandSafeCloseAsync(NANDFileInfo* info, NANDCallback cb, NANDCommandBlock* block, BOOL simple_flag);

static inline u32 getUniqNo(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 no = s_uniqNo++;
    OSRestoreInterrupts(enabled);
    return no;
}

static s32 nandOpen(const char* path, u8 accType, NANDCommandBlock* block, BOOL async_flag, BOOL privilege_flag) {
    char absPath[64] = "";
    u32 mode = 0;

    nandGenerateAbsPath(absPath, path);
    if (!privilege_flag && nandIsPrivatePath(absPath)) {
        return -102;
    }

    switch (accType) {
    case 3:
        mode = 3;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    }

    if (async_flag) {
        return ISFS_OpenAsync(absPath, mode, nandOpenCallback, block);
    } else {
        return ISFS_Open(absPath, mode);
    }
}

s32 NANDOpen(const char* path, NANDFileInfo* info, u8 accType) {
    s32 fd;

    if (!nandIsInitialized()) {
        return -128;
    }

    fd = nandOpen(path, accType, 0, FALSE, FALSE);
    if (fd >= 0) {
        info->fileDescriptor = fd;
        info->mark = 1;
        return 0;
    }
    return nandConvertErrorCode(fd);
}

s32 NANDPrivateOpen(const char* path, NANDFileInfo* info, u8 accType) {
    s32 fd;

    if (!nandIsInitialized()) {
        return -128;
    }

    fd = nandOpen(path, accType, 0, FALSE, TRUE);
    if (fd >= 0) {
        info->fileDescriptor = fd;
        info->mark = 1;
        return 0;
    }
    return nandConvertErrorCode(fd);
}

s32 NANDOpenAsync(const char* path, NANDFileInfo* info, u8 accType, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }

    block->callback = cb;
    block->fileInfo = info;
    return nandConvertErrorCode(nandOpen(path, accType, block, TRUE, FALSE));
}

s32 NANDPrivateOpenAsync(const char* path, NANDFileInfo* info, u8 accType, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }

    block->callback = cb;
    block->fileInfo = info;
    return nandConvertErrorCode(nandOpen(path, accType, block, TRUE, TRUE));
}

static void nandOpenCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    if (result >= 0) {
        b->fileInfo->fileDescriptor = result;
        b->fileInfo->stage = 2;
        b->fileInfo->mark = 1;
        b->callback(0, b);
    } else {
        b->callback(nandConvertErrorCode(result), b);
    }
}

s32 NANDClose(NANDFileInfo* info) {
    s32 err;

    if (!nandIsInitialized()) {
        return -128;
    }

    if (info->mark != 1) {
        return -8;
    }

    err = ISFS_Close(info->fileDescriptor);
    if (err == 0) {
        info->mark = 2;
    }
    return nandConvertErrorCode(err);
}

s32 NANDCloseAsync(NANDFileInfo* info, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }

    if (info->mark != 1) {
        return -8;
    }

    block->callback = cb;
    block->fileInfo = info;
    return nandConvertErrorCode(ISFS_CloseAsync(info->fileDescriptor, nandCloseCallback, block));
}

s32 NANDSimpleSafeOpen(const char* path, NANDFileInfo* info, u8 accType, void* buf, u32 length) {
    return nandSafeOpen(path, info, accType, buf, length, FALSE, TRUE);
}

static inline s32 nandCopyFile(s32 dstFd, s32 srcFd, void* buf, u32 length) {
    for (;;) {
        s32 n = ISFS_Read(srcFd, buf, length);
        if (n == 0) {
            return 0;
        } else if (n < 0) {
            return n;
        } else {
            s32 w = ISFS_Write(dstFd, buf, (u32)n);
            if (w < 0) {
                return w;
            }
        }
    }
}

static s32 nandSafeOpen(const char* path, NANDFileInfo* info, u8 accType, void* buf, u32 length, BOOL privilege_flag, BOOL simple_flag) {
    if (!nandIsInitialized()) {
        return -128;
    }

    if (simple_flag && (length & 0x3FFF)) {
        return -8;
    }

    info->accType = accType;
    info->stage = 0;
    nandGenerateAbsPath(info->origPath, path);

    if (!privilege_flag && nandIsPrivatePath(info->origPath)) {
        return -1;
    }

    if (accType == 1) {
        s32 fd = ISFS_Open(info->origPath, 1);
        if (fd >= 0) {
            info->fileDescriptor = fd;
            info->stage = 2;
            if (!simple_flag) {
                info->mark = 3;
            } else {
                info->mark = 5;
            }
            return 0;
        }
        return nandConvertErrorCode(fd);
    } else if (accType == 2 || accType == 3) {
        u32 ownerId, attr, ownerAcc, groupAcc, othersAcc;
        u16 groupId;
        s32 err;
        u32 uniqNo = -1;
        char relName[13] = "";
        char tmpDir[64];

        err = ISFS_CreateDir("/tmp/sys", 0, 3, 3, 3);
        if (err != 0 && err != -105) {
            return nandConvertErrorCode(err);
        }
        info->stage = 1;

        err = ISFS_GetAttr(info->origPath, &ownerId, &groupId, &attr, &ownerAcc, &groupAcc, &othersAcc);
        if (err != 0) {
            return nandConvertErrorCode(err);
        }

        info->origFd = ISFS_Open(info->origPath, 1);
        if (info->origFd < 0) {
            return nandConvertErrorCode(info->origFd);
        }
        info->stage = 2;

        if (!simple_flag) {
            uniqNo = getUniqNo();
            sprintf(tmpDir, "%s/%08x", "/tmp/sys", uniqNo);
            err = ISFS_CreateDir(tmpDir, 0, 3, 0, 0);
            if (err != 0) {
                return nandConvertErrorCode(err);
            }
            info->stage = 3;
        }

        nandGetRelativeName(relName, info->origPath);
        if (!simple_flag) {
            sprintf(info->tmpPath, "%s/%08x/%s", "/tmp/sys", uniqNo, relName);
        } else {
            sprintf(info->tmpPath, "%s/%s", "/tmp/sys", relName);
        }

        err = ISFS_CreateFile(info->tmpPath, attr, ownerAcc, groupAcc, othersAcc);
        if (err != 0) {
            return nandConvertErrorCode(err);
        }
        info->stage = 4;

        if (accType == 2) {
            info->fileDescriptor = ISFS_Open(info->tmpPath, 2);
        } else if (accType == 3) {
            info->fileDescriptor = ISFS_Open(info->tmpPath, 3);
        }
        if (info->fileDescriptor < 0) {
            return nandConvertErrorCode(info->fileDescriptor);
        }
        info->stage = 5;

        err = nandCopyFile(info->fileDescriptor, info->origFd, buf, length);
        if (err != 0) {
            return nandConvertErrorCode(err);
        }

        err = ISFS_Seek(info->fileDescriptor, 0, 0);
        if (err != 0) {
            return nandConvertErrorCode(err);
        }

        if (simple_flag) {
            info->mark = 5;
        } else {
            info->mark = 3;
        }
        return nandConvertErrorCode(0);
    }

    return -8;
}

s32 NANDSimpleSafeClose(NANDFileInfo* info) {
    return nandSafeClose(info, TRUE);
}

static s32 nandSafeClose(NANDFileInfo* info, BOOL simple_flag) {
    char tmpDir[64] = "";

    if (!nandIsInitialized()) {
        return -128;
    }

    if ((info->mark != 3 || simple_flag) && (info->mark != 5 || !simple_flag)) {
        return -8;
    }

    if (info->accType == 1) {
        s32 err = ISFS_Close(info->fileDescriptor);
        if (err == 0) {
            info->stage = 7;
            if (!simple_flag) {
                info->mark = 4;
            } else {
                info->mark = 6;
            }
        }
        return nandConvertErrorCode(err);
    } else if (info->accType == 2 || info->accType == 3) {
        s32 err = ISFS_Close(info->fileDescriptor);
        if (err != 0) {
            return nandConvertErrorCode(err);
        }
        info->stage = 6;

        err = ISFS_Close(info->origFd);
        if (err != 0) {
            return nandConvertErrorCode(err);
        }
        info->stage = 7;

        err = ISFS_Rename(info->tmpPath, info->origPath);
        if (err != 0) {
            return nandConvertErrorCode(err);
        }
        info->stage = 8;

        if (!simple_flag) {
            nandGetParentDirectory(tmpDir, info->tmpPath);
            err = ISFS_Delete(tmpDir);
            if (err == 0) {
                info->stage = 9;
                info->mark = 4;
            }
        } else {
            info->mark = 6;
        }
        return nandConvertErrorCode(err);
    }

    OSReport("Illegal NANDFileInfo.\n");
    return -8;
}

s32 NANDSimpleSafeOpenAsync(const char* path, NANDFileInfo* info, u8 accType, void* buf, u32 length, NANDCallback cb, NANDCommandBlock* block) {
    return nandSafeOpenAsync(path, info, accType, buf, length, cb, block, FALSE, TRUE);
}

static s32 nandSafeOpenAsync(const char* path, NANDFileInfo* info, u8 accType, void* buf, u32 length, NANDCallback cb, NANDCommandBlock* block, BOOL privilege_flag, BOOL simple_flag) {
    if (!nandIsInitialized()) {
        return -128;
    }

    if (simple_flag && (length & 0x3FFF)) {
        return -8;
    }

    info->accType = accType;
    info->stage = 0;
    block->simpleFlag = simple_flag;
    nandGenerateAbsPath(info->origPath, path);

    if (!privilege_flag && nandIsPrivatePath(info->origPath)) {
        return -1;
    }

    if (accType == 1) {
        s32 err;
        block->fileInfo = info;
        block->callback = cb;
        err = ISFS_OpenAsync(info->origPath, 1, nandReadOpenCallback, block);
        if (err == 0) {
            return 0;
        } else {
            return nandConvertErrorCode(err);
        }
    } else if (accType == 2 || accType == 3) {
        s32 err;
        block->fileInfo = info;
        block->callback = cb;
        block->state = 0;
        block->copyBuf = buf;
        block->bufLength = length;
        err = ISFS_CreateDirAsync("/tmp/sys", 0, 3, 3, 3, nandSafeOpenCallback, block);
        return err == 0 ? 0 : nandConvertErrorCode(err);
    }

    return -8;
}

static void nandSafeOpenCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;

    if (result >= 0 || (result == -105 && ((NANDCommandBlock*)ctxt)->state == 0)) {
        s32 err = -117;
        NANDFileInfo* info;
        b = (NANDCommandBlock*)ctxt;
        info = b->fileInfo;

        if (b->state == 0) {
            info->stage = 1;
        }
        if (b->state == 2) {
            info->origFd = result;
            info->stage = 2;
        }

        if (b->state == 2 && b->simpleFlag) {
            b->state += 2;
        } else {
            b->state++;
        }

        switch (b->state) {
        case 1:
            err = ISFS_GetAttrAsync(info->origPath, &b->ownerId, &b->groupId, &b->attr,
                                    &b->ownerAcc, &b->groupAcc, &b->othersAcc, nandSafeOpenCallback, b);
            break;
        case 2:
            err = ISFS_OpenAsync(info->origPath, 1, nandSafeOpenCallback, b);
            break;
        case 3: {
            char tmpDir[64];
            b->uniqNo = getUniqNo();
            sprintf(tmpDir, "%s/%08x", "/tmp/sys", b->uniqNo);
            err = ISFS_CreateDirAsync(tmpDir, 0, 3, 0, 0, nandSafeOpenCallback, b);
            break;
        }
        case 4: {
            char relName[16];
            nandGetRelativeName(relName, info->origPath);
            if (!b->simpleFlag) {
                info->stage = 3;
                sprintf(info->tmpPath, "%s/%08x/%s", "/tmp/sys", b->uniqNo, relName);
            } else {
                sprintf(info->tmpPath, "%s/%s", "/tmp/sys", relName);
            }
            err = ISFS_CreateFileAsync(info->tmpPath, b->attr, b->ownerAcc, b->groupAcc, b->othersAcc,
                                       nandSafeOpenCallback, b);
            break;
        }
        case 5:
            info->stage = 4;
            if (info->accType == 2) {
                err = ISFS_OpenAsync(info->tmpPath, 2, nandSafeOpenCallback, b);
            } else if (info->accType == 3) {
                err = ISFS_OpenAsync(info->tmpPath, 3, nandSafeOpenCallback, b);
            } else {
                err = -117;
            }
            break;
        case 6:
            info->fileDescriptor = result;
            info->stage = 5;
            b->state = 7;
            err = ISFS_ReadAsync(info->origFd, b->copyBuf, b->bufLength, nandSafeOpenCallback, b);
            break;
        case 7:
            err = ISFS_ReadAsync(info->origFd, b->copyBuf, b->bufLength, nandSafeOpenCallback, b);
            break;
        case 8:
            if (result > 0) {
                b->state = 6;
                err = ISFS_WriteAsync(info->fileDescriptor, b->copyBuf, (u32)result, nandSafeOpenCallback, b);
            } else if (result == 0) {
                err = ISFS_SeekAsync(info->fileDescriptor, 0, 0, nandSafeOpenCallback, b);
            }
            break;
        case 9:
            if (result == 0) {
                if (!b->simpleFlag) {
                    info->mark = 3;
                } else {
                    info->mark = 5;
                }
                b->callback(nandConvertErrorCode(0), b);
                return;
            } else {
                b->callback(nandConvertErrorCode(result), b);
                return;
            }
        }

        if (err != 0) {
            b->callback(nandConvertErrorCode(err), b);
        }
    } else {
        b->callback(nandConvertErrorCode(result), b);
    }
}

static void nandReadOpenCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    if (result >= 0) {
        b->fileInfo->fileDescriptor = result;
        b->fileInfo->stage = 2;
        if (!b->simpleFlag) {
            b->fileInfo->mark = 3;
        } else {
            b->fileInfo->mark = 5;
        }
        b->callback(0, b);
    } else {
        b->callback(nandConvertErrorCode(result), b);
    }
}

s32 NANDSimpleSafeCloseAsync(NANDFileInfo* info, NANDCallback cb, NANDCommandBlock* block) {
    return nandSafeCloseAsync(info, cb, block, TRUE);
}

static s32 nandSafeCloseAsync(NANDFileInfo* info, NANDCallback cb, NANDCommandBlock* block, BOOL simple_flag) {
    s32 err;

    if (!nandIsInitialized()) {
        return -128;
    }

    if ((info->mark != 3 || simple_flag) && (info->mark != 5 || !simple_flag)) {
        return -8;
    }

    block->simpleFlag = simple_flag;

    if (info->accType == 1) {
        block->fileInfo = info;
        block->callback = cb;
        err = ISFS_CloseAsync(info->fileDescriptor, nandReadCloseCallback, block);
    } else if (info->accType == 2 || info->accType == 3) {
        block->fileInfo = info;
        block->callback = cb;
        block->state = 10;
        err = ISFS_CloseAsync(info->fileDescriptor, nandSafeCloseCallback, block);
    } else {
        err = -101;
    }

    return nandConvertErrorCode(err);
}

static void nandSafeCloseCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    if (result == 0) {
        s32 err = -117;
        NANDFileInfo* info = b->fileInfo;

        if (b->state == 12) {
            info->stage = 8;
        }

        if (b->state == 12 && b->simpleFlag) {
            b->state += 2;
        } else {
            b->state++;
        }

        if (b->state == 11) {
            info->stage = 6;
            err = ISFS_CloseAsync(info->origFd, nandSafeCloseCallback, b);
        } else if (b->state == 12) {
            info->stage = 7;
            err = ISFS_RenameAsync(info->tmpPath, info->origPath, nandSafeCloseCallback, b);
        } else if (b->state == 13) {
            char tmpDir[64] = "";
            nandGetParentDirectory(tmpDir, info->tmpPath);
            err = ISFS_DeleteAsync(tmpDir, nandSafeCloseCallback, b);
        } else if (b->state == 14) {
            if (!b->simpleFlag) {
                info->stage = 9;
            }
            info->mark = 4;
            b->callback(nandConvertErrorCode(result), b);
            return;
        }

        if (err != 0) {
            b->callback(nandConvertErrorCode(err), b);
        }
    } else {
        b->callback(nandConvertErrorCode(result), b);
    }
}

static void nandReadCloseCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    if (result == 0) {
        b->fileInfo->stage = 7;
        b->fileInfo->mark = 4;
    }
    b->callback(nandConvertErrorCode(result), b);
}

static void nandCloseCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    if (result == 0) {
        b->fileInfo->stage = 7;
        b->fileInfo->mark = 2;
    }
    b->callback(nandConvertErrorCode(result), b);
}

s32 nandSafeCancel(NANDFileInfo* info) {
    if (!nandIsInitialized()) {
        return -128;
    }

    if (info->accType == 1) {
        if (info->stage == 0) {
            return 0;
        } else if (info->stage == 2) {
            return nandConvertErrorCode(ISFS_Close(info->fileDescriptor));
        } else {
            return -8;
        }
    } else if (info->accType == 2 || info->accType == 3) {
        if (info->stage == 8) {
            return -8;
        }
        if (info->stage == 7) {
            s32 err = ISFS_Delete(info->tmpPath);
            if (err == 0) {
                info->stage = 0;
            } else {
                return nandConvertErrorCode(err);
            }
        }
        if (info->stage == 6) {
            s32 err = ISFS_Delete(info->tmpPath);
            if (err == 0) {
                info->stage = 2;
            } else {
                return nandConvertErrorCode(err);
            }
        }
        if (info->stage == 5) {
            s32 err = ISFS_Close(info->fileDescriptor);
            if (err == 0) {
                info->stage = 4;
            } else {
                return nandConvertErrorCode(err);
            }
        }
        if (info->stage == 4) {
            s32 err = ISFS_Delete(info->tmpPath);
            if (err == 0) {
                info->stage = 2;
            } else {
                return nandConvertErrorCode(err);
            }
        }
        if (info->stage == 2) {
            s32 err = ISFS_Close(info->origFd);
            if (err == 0) {
                info->stage = 0;
            } else {
                return nandConvertErrorCode(err);
            }
        }
        if (info->stage <= 1) {
            return 0;
        }
        return -64;
    }

    return -8;
}
