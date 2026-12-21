typedef unsigned int u32;
typedef int s32;

extern int nandIsInitialized(void);
extern const char* nandGetHomeDir(void);
extern s32 nandConvertErrorCode(s32 err);
extern s32 ISFS_GetUsage(const char* dname, u32* fsBlocks, u32* inode);

static const char* USER_DIR_LIST[] = {
    "/meta",
    "/ticket",
    "/title/00010000",
    "/title/00010001",
    "/title/00010003",
    "/title/00010004",
    "/title/00010005",
    "/title/00010006",
    "/title/00010007",
    "/shared2/title",
    0
};

static s32 calcUsage(u32* fsBlock, u32* inode, const char** dirList) {
    s32 err = -117;
    *fsBlock = 0;
    *inode = 0;

    while (*dirList != 0) {
        u32 tmpFsBlock = 0;
        u32 tmpInode = 0;
        err = ISFS_GetUsage(*dirList, &tmpFsBlock, &tmpInode);
        if (err == 0) {
            *fsBlock += tmpFsBlock;
            *inode += tmpInode;
        } else if (err == -106) {
            err = 0;
        } else {
            break;
        }
        dirList++;
    }

    return err;
}

static inline u32 checkUsage(u32 homeFsBlock, u32 homeInode, u32 userFsBlock, u32 userInode,
                             u32 fsBlock, u32 inode) {
    u32 ans = 0;

    if (homeFsBlock + fsBlock > 1024) {
        ans |= 1;
    }
    if (homeInode + inode > 33) {
        ans |= 2;
    }
    if (userFsBlock + fsBlock > 17408) {
        ans |= 4;
    }
    if (userInode + inode > 4000) {
        ans |= 8;
    }

    return ans;
}

s32 NANDCheck(u32 fsBlock, u32 inode, u32* answer) {
    u32 homeFsBlock = -1;
    u32 homeInode = -1;
    u32 userFsBlock = -1;
    u32 userInode = -1;
    s32 err;

    if (!nandIsInitialized()) {
        return -128;
    }

    err = ISFS_GetUsage(nandGetHomeDir(), &homeFsBlock, &homeInode);
    if (err != 0) {
        return nandConvertErrorCode(err);
    }

    err = calcUsage(&userFsBlock, &userInode, USER_DIR_LIST);
    if (err != 0) {
        return nandConvertErrorCode(err);
    }

    *answer = checkUsage(homeFsBlock, homeInode, userFsBlock, userInode, fsBlock, inode);
    return 0;
}
