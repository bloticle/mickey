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

typedef struct NANDStatus {
    u32 ownerId;
    u16 groupId;
    u8 attribute;
    u8 permission;
} NANDStatus;

typedef struct NANDCommandBlock NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock* block);
struct NANDCommandBlock {
    void* userData;
    NANDCallback callback;
    NANDFileInfo* fileInfo;
    void* bytes;
    u32 inodes;
    NANDStatus* status;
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

extern u32 strlen(const char* s);
extern char* strcpy(char* dst, const char* src);

extern BOOL nandIsInitialized(void);
extern BOOL nandIsRelativePath(const char* path);
extern BOOL nandIsPrivatePath(const char* path);
extern BOOL nandIsUnderPrivatePath(const char* path);
extern void nandGenerateAbsPath(char* abs, const char* path);
extern void nandGetRelativeName(char* name, const char* path);
extern void nandCallback(s32 result, void* ctxt);
extern s32 nandConvertErrorCode(s32 err);

extern s32 ISFS_CreateFile(const char* filepath, u32 attributes, u32 owner_perm, u32 group_perm, u32 other_perm);
extern s32 ISFS_CreateFileAsync(const char* filepath, u32 attributes, u32 owner_perm, u32 group_perm, u32 other_perm, ISFSCallback cb, void* ctxt);
extern s32 ISFS_CreateDir(const char* dname, u32 attributes, u32 owner_perm, u32 group_perm, u32 other_perm);
extern s32 ISFS_CreateDirAsync(const char* dname, u32 attributes, u32 owner_perm, u32 group_perm, u32 other_perm, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Delete(const char* filepath);
extern s32 ISFS_DeleteAsync(const char* filepath, ISFSCallback cb, void* ctxt);
extern s32 ISFS_GetAttr(const char* filepath, u32* uid, u16* gid, u32* attr, u32* owner_perm, u32* group_perm, u32* other_perm);
extern s32 ISFS_GetAttrAsync(const char* filepath, u32* uid, u16* gid, u32* attr, u32* owner_perm, u32* group_perm, u32* other_perm, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Read(ISFSFileDescriptor fd, void* buffer, u32 length);
extern s32 ISFS_ReadAsync(ISFSFileDescriptor fd, void* buffer, u32 length, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Write(ISFSFileDescriptor fd, const void* buffer, u32 length);
extern s32 ISFS_WriteAsync(ISFSFileDescriptor fd, const void* buffer, u32 length, ISFSCallback cb, void* ctxt);
extern s32 ISFS_Seek(ISFSFileDescriptor fd, s32 offset, s32 whence);
extern s32 ISFS_SeekAsync(ISFSFileDescriptor fd, s32 offset, s32 whence, ISFSCallback cb, void* ctxt);
extern s32 ISFS_GetFileStats(ISFSFileDescriptor fd, void* stats);

static void nandComposePerm(u8* perm, u32 ownerAcc, u32 groupAcc, u32 othersAcc);
static void nandSplitPerm(u8 perm, u32* ownerAcc, u32* groupAcc, u32* othersAcc);
static BOOL nandInspectName(const char* name);

static s32 nandCreate(const char* path, u8 perm, u8 attr, NANDCommandBlock* block, BOOL async_flag, BOOL privilege_flag) {
    char absPath[64] = "";
    u32 owner = 0, group = 0, others = 0;

    if (!nandInspectName(path)) {
        return -101;
    }

    nandGenerateAbsPath(absPath, path);
    if (!privilege_flag && nandIsPrivatePath(absPath)) {
        return -102;
    }

    if (!(perm & 0x10)) {
        return -101;
    }

    nandSplitPerm(perm, &owner, &group, &others);

    if (async_flag) {
        return ISFS_CreateFileAsync(absPath, attr, owner, group, others, nandCallback, block);
    } else {
        return ISFS_CreateFile(absPath, attr, owner, group, others);
    }
}

s32 NANDCreate(const char* path, u8 perm, u8 attr) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(nandCreate(path, perm, attr, 0, FALSE, FALSE));
}

s32 NANDPrivateCreate(const char* path, u8 perm, u8 attr) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(nandCreate(path, perm, attr, 0, FALSE, TRUE));
}

s32 NANDPrivateCreateAsync(const char* path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandCreate(path, perm, attr, block, TRUE, TRUE));
}

s32 NANDDelete(const char* path) {
    if (!nandIsInitialized()) {
        return -128;
    }

    {
        char absPath[64] = "";
        s32 err;
        nandGenerateAbsPath(absPath, path);
        if (nandIsPrivatePath(absPath)) {
            err = -102;
        } else {
            err = ISFS_Delete(absPath);
        }
        return nandConvertErrorCode(err);
    }
}

s32 NANDPrivateDelete(const char* path) {
    if (!nandIsInitialized()) {
        return -128;
    }

    {
        char absPath[64] = "";
        nandGenerateAbsPath(absPath, path);
        return nandConvertErrorCode(ISFS_Delete(absPath));
    }
}

s32 NANDPrivateDeleteAsync(const char* path, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }

    block->callback = cb;
    {
        char absPath[64] = "";
        nandGenerateAbsPath(absPath, path);
        return nandConvertErrorCode(ISFS_DeleteAsync(absPath, nandCallback, block));
    }
}

s32 NANDRead(NANDFileInfo* info, void* buf, u32 length) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(ISFS_Read(info->fileDescriptor, buf, length));
}

s32 NANDReadAsync(NANDFileInfo* info, void* buf, u32 length, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(ISFS_ReadAsync(info->fileDescriptor, buf, length, nandCallback, block));
}

s32 NANDWrite(NANDFileInfo* info, const void* buf, u32 length) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(ISFS_Write(info->fileDescriptor, buf, length));
}

s32 NANDWriteAsync(NANDFileInfo* info, const void* buf, u32 length, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(ISFS_WriteAsync(info->fileDescriptor, buf, length, nandCallback, block));
}

static inline s32 nandSeek(NANDFileInfo* info, s32 offset, s32 whence, NANDCommandBlock* block, BOOL async_flag) {
    s32 isfsWhence = -1;
    s32 fd = info->fileDescriptor;
    switch (whence) {
    case 0:
        isfsWhence = 0;
        break;
    case 1:
        isfsWhence = 1;
        break;
    case 2:
        isfsWhence = 2;
        break;
    }
    if (async_flag) {
        return ISFS_SeekAsync(fd, offset, isfsWhence, nandCallback, block);
    } else {
        return ISFS_Seek(fd, offset, isfsWhence);
    }
}

s32 NANDSeek(NANDFileInfo* info, s32 offset, s32 whence) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(nandSeek(info, offset, whence, 0, FALSE));
}

s32 NANDSeekAsync(NANDFileInfo* info, s32 offset, s32 whence, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandSeek(info, offset, whence, block, TRUE));
}

static s32 nandCreateDir(const char* path, u8 perm, u8 attr, NANDCommandBlock* block, BOOL async_flag, BOOL privilege_flag) {
    char absPath[64] = "";

    if (!nandInspectName(path)) {
        return -101;
    }

    nandGenerateAbsPath(absPath, path);
    if (!privilege_flag && nandIsPrivatePath(absPath)) {
        return -102;
    }

    if (!(perm & 0x10)) {
        return -101;
    }

    {
        u32 owner = 0, group = 0, others = 0;
        nandSplitPerm(perm, &owner, &group, &others);

        if (async_flag) {
            return ISFS_CreateDirAsync(absPath, attr, owner, group, others, nandCallback, block);
        } else {
            return ISFS_CreateDir(absPath, attr, owner, group, others);
        }
    }
}

s32 NANDPrivateCreateDirAsync(const char* path, u8 perm, u8 attr, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandCreateDir(path, perm, attr, block, TRUE, TRUE));
}

static inline s32 nandGetFileStats(NANDFileInfo* info, u32* length, u32* pos) {
    u32 stats[2] __attribute__((aligned(32)));
    s32 err = ISFS_GetFileStats(info->fileDescriptor, stats);
    if (err == 0) {
        if (length != 0) {
            *length = stats[0];
        }
        if (pos != 0) {
            *pos = stats[1];
        }
    }
    return err;
}

s32 NANDGetLength(NANDFileInfo* info, u32* length) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(nandGetFileStats(info, length, 0));
}

static void nandComposePerm(u8* perm, u32 ownerAcc, u32 groupAcc, u32 othersAcc) {
    u32 p = 0;

    if (ownerAcc & 1) {
        p |= 0x10;
    }
    if (ownerAcc & 2) {
        p |= 0x20;
    }
    if (groupAcc & 1) {
        p |= 0x04;
    }
    if (groupAcc & 2) {
        p |= 0x08;
    }
    if (othersAcc & 1) {
        p |= 0x01;
    }
    if (othersAcc & 2) {
        p |= 0x02;
    }
    *perm = (u8)p;
}

static void nandSplitPerm(u8 perm, u32* ownerAcc, u32* groupAcc, u32* othersAcc) {
    *ownerAcc = 0;
    *groupAcc = 0;
    *othersAcc = 0;

    if (perm & 0x10) {
        *ownerAcc |= 1;
    }
    if (perm & 0x20) {
        *ownerAcc |= 2;
    }
    if (perm & 0x04) {
        *groupAcc |= 1;
    }
    if (perm & 0x08) {
        *groupAcc |= 2;
    }
    if (perm & 0x01) {
        *othersAcc |= 1;
    }
    if (perm & 0x02) {
        *othersAcc |= 2;
    }
}

static void nandGetStatusCallback(s32 result, void* ctxt);

static s32 nandGetStatus(const char* path, NANDStatus* stat, NANDCommandBlock* block, BOOL async_flag, BOOL privilege_flag) {
    char absPath[64] = "";

    nandGenerateAbsPath(absPath, path);
    if (!privilege_flag && nandIsUnderPrivatePath(absPath)) {
        return -102;
    }

    if (async_flag) {
        return ISFS_GetAttrAsync(absPath, &stat->ownerId, &stat->groupId, &block->attr,
                                 &block->ownerAcc, &block->groupAcc, &block->othersAcc,
                                 nandGetStatusCallback, block);
    } else {
        u32 attr = 0, ownerAcc = 0, groupAcc = 0, othersAcc = 0;
        s32 err = ISFS_GetAttr(absPath, &stat->ownerId, &stat->groupId, &attr,
                               &ownerAcc, &groupAcc, &othersAcc);
        if (err == 0) {
            nandComposePerm(&stat->permission, ownerAcc, groupAcc, othersAcc);
            stat->attribute = (u8)attr;
        }
        return err;
    }
}

static void nandGetStatusCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    if (result == 0) {
        NANDStatus* s = b->status;
        s->attribute = (u8)b->attr;
        nandComposePerm(&s->permission, b->ownerAcc, b->groupAcc, b->othersAcc);
    }
    b->callback(nandConvertErrorCode(result), b);
}

s32 NANDPrivateGetStatus(const char* path, NANDStatus* stat) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(nandGetStatus(path, stat, 0, FALSE, TRUE));
}

s32 NANDPrivateGetStatusAsync(const char* path, NANDStatus* stat, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    block->status = stat;
    return nandConvertErrorCode(nandGetStatus(path, stat, block, TRUE, TRUE));
}

static inline BOOL isValidChar(const char c) {
    const char chars[66] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-_./";
    int i;
    for (i = 0; i < 66; i++) {
        if (c == chars[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

static BOOL nandInspectName(const char* name) {
    int len = (int)strlen(name);
    if (len == 0) {
        return FALSE;
    }

    if (nandIsRelativePath(name)) {
        u32 i;
        for (i = 0; i < (u32)len; i++) {
            if (!isValidChar(name[i])) {
                return FALSE;
            }
        }
    } else {
        char buf[64];
        char rel[16];
        u32 relLen;
        u32 i;

        strcpy(buf, name);
        if ((buf - 1)[len] == '/' && len - 1 != 0) {
            (buf - 1)[len] = '\0';
        }
        nandGetRelativeName(rel, buf);
        relLen = strlen(rel);
        for (i = 0; i < relLen; i++) {
            if (!isValidChar(rel[i])) {
                return FALSE;
            }
        }
    }

    return TRUE;
}
