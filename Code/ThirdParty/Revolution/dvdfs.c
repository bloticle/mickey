#define NULL ((void*)0)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef struct OSThreadLink {
    void* next;
    void* prev;
} OSThreadLink;

typedef struct OSThreadQueue {
    void* head;
    void* tail;
} OSThreadQueue;

typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock* block);

struct DVDCommandBlock {
    DVDCommandBlock* next;
    DVDCommandBlock* prev;
    u32 command;
    volatile s32 state;
    u32 offset;
    u32 length;
    void* addr;
    u32 currTransferSize;
    u32 transferredSize;
    void* id;
    DVDCBCallback callback;
    void* userData;
};

typedef struct DVDFileInfo DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo* fileInfo);

struct DVDFileInfo {
    DVDCommandBlock cb;
    u32 startAddr;
    u32 length;
    DVDCallback callback;
};

typedef struct {
    u32 entryNum;
    u32 location;
    u32 next;
} DVDDir;

typedef struct {
    u32 entryNum;
    BOOL isDir;
    char* name;
} DVDDirEntry;

typedef struct {
    unsigned int isDirAndStringOff;
    unsigned int parentOrPosition;
    unsigned int nextEntryOrLength;
} FstEntry;

typedef struct {
    u8 _pad[0x38];
    void* FSTLocation;
} DVDBootInfo;

typedef struct __ctype_cmpt {
    char _pad[0x10];
    unsigned char* lower_map_ptr;
} __ctype_cmpt;

typedef struct __locale {
    char _pad[0x38];
    __ctype_cmpt* ctype_cmpt_ptr;
} __locale;

extern __locale _current_locale;

static inline int __msl_tolower(int c) {
    return (c < 0 || c >= 256) ? c : (int)_current_locale.ctype_cmpt_ptr->lower_map_ptr[c];
}

extern void OSPanic(const char* file, int line, const char* msg, ...);
extern void OSReport(const char* msg, ...);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSSleepThread(OSThreadQueue* queue);
extern void OSWakeupThread(OSThreadQueue* queue);

extern BOOL DVDReadAbsAsyncPrio(DVDCommandBlock* block, void* addr, s32 length,
                                s32 offset, DVDCBCallback callback, s32 prio);
extern BOOL DVDCancel(DVDCommandBlock* block);

extern u32 __DVDLayout;
extern u32 __DVDShift;

BOOL __DVDLongFileNameFlag = TRUE;

static DVDBootInfo* BootInfo;
static FstEntry* FstStart;
static char* FstStringStart;
static u32 MaxEntryNum;
static u32 currentDirectory = 0;
OSThreadQueue __DVDThreadQueue;

#define entryIsDir(i) (((FstStart[i].isDirAndStringOff & 0xff000000) == 0) ? FALSE : TRUE)
#define stringOff(i) (FstStart[i].isDirAndStringOff & ~0xff000000)
#define parentDir(i) (FstStart[i].parentOrPosition)
#define nextDir(i) (FstStart[i].nextEntryOrLength)
#define filePosition(i) (FstStart[i].parentOrPosition)
#define fileLength(i) (FstStart[i].nextEntryOrLength)

void __DVDFSInit(void) {
    BootInfo = (DVDBootInfo*)0x80000000;
    FstStart = (FstEntry*)BootInfo->FSTLocation;
    if (FstStart != NULL) {
        MaxEntryNum = FstStart[0].nextEntryOrLength;
        FstStringStart = (char*)&FstStart[MaxEntryNum];
    }
}

static inline BOOL isSame(const char* path, const char* string) {
    while (*string != '\0') {
        if (__msl_tolower(*path++) != __msl_tolower(*string++)) {
            return FALSE;
        }
    }
    if (*path == '/' || *path == '\0') {
        return TRUE;
    }
    return FALSE;
}

s32 DVDConvertPathToEntrynum(const char* pathPtr) {
    const char* ptr;
    char* stringPtr;
    BOOL isDir;
    u32 length;
    u32 dirLookAt;
    u32 i;
    const char* origPathPtr = pathPtr;
    const char* extentionStart;
    BOOL illegal;
    BOOL extention;

    dirLookAt = currentDirectory;

    while (1) {
        if (*pathPtr == '\0') {
            return (s32)dirLookAt;
        } else if (*pathPtr == '/') {
            dirLookAt = 0;
            pathPtr++;
            continue;
        } else if (*pathPtr == '.') {
            if (*(pathPtr + 1) == '.') {
                if (*(pathPtr + 2) == '/') {
                    dirLookAt = parentDir(dirLookAt);
                    pathPtr += 3;
                    continue;
                } else if (*(pathPtr + 2) == '\0') {
                    return (s32)parentDir(dirLookAt);
                }
            } else if (*(pathPtr + 1) == '/') {
                pathPtr += 2;
                continue;
            } else if (*(pathPtr + 1) == '\0') {
                return (s32)dirLookAt;
            }
        }

        if (__DVDLongFileNameFlag == FALSE) {
            extention = FALSE;
            illegal = FALSE;

            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {
                if (*ptr == '.') {
                    if ((ptr - pathPtr > 8) || (extention == TRUE)) {
                        illegal = TRUE;
                        break;
                    }
                    extention = TRUE;
                    extentionStart = ptr + 1;
                } else if (*ptr == ' ') {
                    illegal = TRUE;
                }
            }

            if ((extention == TRUE) && (ptr - extentionStart > 3)) {
                illegal = TRUE;
            }

            if (illegal) {
                OSPanic("dvdfs.c", 0x1c4,
                        "DVDConvertEntrynumToPath(possibly DVDOpen or DVDChangeDir or DVDOpenDir): "
                        "specified directory or file (%s) doesn't match standard 8.3 format. "
                        "This is a temporary restriction and will be removed soon\n",
                        origPathPtr);
            }
        } else {
            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {
            }
        }

        isDir = (*ptr == '\0') ? FALSE : TRUE;
        length = (u32)(ptr - pathPtr);

        ptr = pathPtr;

        for (i = dirLookAt + 1; i < nextDir(dirLookAt);
             i = entryIsDir(i) ? nextDir(i) : (i + 1)) {
            if ((entryIsDir(i) == FALSE) && (isDir == TRUE)) {
                continue;
            }

            stringPtr = FstStringStart + stringOff(i);

            if (isSame(ptr, stringPtr) == TRUE) {
                goto next_hier;
            }
        }

        return -1;

    next_hier:
        if (!isDir) {
            return (s32)i;
        }

        dirLookAt = i;
        pathPtr += length + 1;
    }
}

BOOL DVDEntrynumIsDir(s32 entrynum) {
    return entryIsDir(entrynum);
}

BOOL DVDFastOpen(s32 entrynum, DVDFileInfo* fileInfo) {
    if ((entrynum < 0) || ((u32)entrynum >= MaxEntryNum) || entryIsDir(entrynum)) {
        return FALSE;
    }

    fileInfo->startAddr = filePosition(entrynum) >> __DVDShift;
    fileInfo->length = fileLength(entrynum);
    fileInfo->callback = (DVDCallback)NULL;
    fileInfo->cb.state = 0;

    return TRUE;
}

static u32 entryToPath(u32 entry, char* path, u32 maxlen);

static inline u32 myStrncpy(char* dest, char* src, u32 maxlen) {
    u32 i = maxlen;

    while ((i > 0) && (*src != 0)) {
        *dest++ = *src++;
        i--;
    }

    return (maxlen - i);
}

static inline BOOL DVDConvertEntrynumToPath(s32 entrynum, char* path, u32 maxlen) {
    u32 loc;

    loc = entryToPath((u32)entrynum, path, maxlen);

    if (loc == maxlen) {
        path[maxlen - 1] = '\0';
        return FALSE;
    }

    if (entryIsDir(entrynum)) {
        if (loc == maxlen - 1) {
            path[loc] = '\0';
            return FALSE;
        }
        path[loc++] = '/';
    }

    path[loc] = '\0';
    return TRUE;
}

BOOL DVDOpen(const char* fileName, DVDFileInfo* fileInfo) {
    s32 entry;
    char currentDir[128];

    entry = DVDConvertPathToEntrynum(fileName);

    if (0 > entry) {
        DVDConvertEntrynumToPath((s32)currentDirectory, currentDir, 128);
        OSReport("Warning: DVDOpen(): file '%s' was not found under %s.\n",
                 fileName, currentDir);
        return FALSE;
    }

    if (entryIsDir(entry)) {
        return FALSE;
    }

    fileInfo->startAddr = filePosition(entry) >> __DVDShift;
    fileInfo->length = fileLength(entry);
    fileInfo->callback = (DVDCallback)NULL;
    fileInfo->cb.state = 0;

    return TRUE;
}

BOOL DVDClose(DVDFileInfo* fileInfo) {
    DVDCancel(&fileInfo->cb);
    return TRUE;
}

static u32 entryToPath(u32 entry, char* path, u32 maxlen) {
    char* name;
    u32 loc;
    u32 parent;

    if (entry == 0) {
        return 0;
    }

    name = FstStringStart + stringOff(entry);

    if (entryIsDir(entry)) {
        parent = parentDir(entry);
    } else {
        for (parent = entry; parent != 0; parent--) {
            if (entryIsDir(parent) && (nextDir(parent) > entry)) {
                break;
            }
        }
    }

    loc = entryToPath(parent, path, maxlen);

    if (loc == maxlen) {
        return loc;
    }

    *(path + loc++) = '/';

    loc += myStrncpy(path + loc, name, maxlen - loc);

    return loc;
}

BOOL DVDGetCurrentDir(char* path, u32 maxlen) {
    return DVDConvertEntrynumToPath((s32)currentDirectory, path, maxlen);
}

static void cbForReadAsync(s32 result, DVDCommandBlock* block);

BOOL DVDReadAsyncPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset,
                      DVDCallback callback, s32 prio) {
    if (!((0 <= offset) && ((u32)offset <= fileInfo->length))) {
        OSPanic("dvdfs.c", 0x34d, "DVDReadAsync(): specified area is out of the file  ");
    }

    if (!((0 <= offset + length) && ((u32)(offset + length) < fileInfo->length + 0x20))) {
        OSPanic("dvdfs.c", 0x353, "DVDReadAsync(): specified area is out of the file  ");
    }

    fileInfo->callback = callback;
    DVDReadAbsAsyncPrio(&fileInfo->cb, addr, length,
                        (s32)(fileInfo->startAddr + (u32)(offset >> 2)),
                        cbForReadAsync, prio);
    return TRUE;
}

static void cbForReadAsync(s32 result, DVDCommandBlock* block) {
    DVDFileInfo* fileInfo;

    fileInfo = (DVDFileInfo*)((char*)block - 0x0);
    if (fileInfo->callback) {
        (fileInfo->callback)(result, fileInfo);
    }
}

static void cbForReadSync(s32 result, DVDCommandBlock* block);

s32 DVDReadPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio) {
    BOOL result;
    DVDCommandBlock* block;
    s32 state;
    BOOL enabled;
    s32 retVal;

    if (!((0 <= offset) && ((u32)offset <= fileInfo->length))) {
        OSPanic("dvdfs.c", 0x393, "DVDRead(): specified area is out of the file  ");
    }

    if (!((0 <= offset + length) && ((u32)(offset + length) < fileInfo->length + 0x20))) {
        OSPanic("dvdfs.c", 0x399, "DVDRead(): specified area is out of the file  ");
    }

    block = &fileInfo->cb;

    result = DVDReadAbsAsyncPrio(block, addr, length,
                                 (s32)(fileInfo->startAddr + (u32)(offset >> 2)),
                                 cbForReadSync, prio);

    if (result == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();
    while (1) {
        state = ((volatile DVDCommandBlock*)block)->state;

        if (state == 0) {
            retVal = (s32)block->transferredSize;
            break;
        }
        if (state == -1) {
            retVal = -1;
            break;
        }
        if (state == 10) {
            retVal = -3;
            break;
        }

        OSSleepThread(&__DVDThreadQueue);
    }
    OSRestoreInterrupts(enabled);
    return retVal;
}

static void cbForReadSync(s32 result, DVDCommandBlock* block) {
    (void)result;
    (void)block;
    OSWakeupThread(&__DVDThreadQueue);
}

BOOL DVDOpenDir(const char* dirName, DVDDir* dir) {
    s32 entry;
    char currentDir[128];

    entry = DVDConvertPathToEntrynum(dirName);

    if (entry < 0) {
        DVDConvertEntrynumToPath((s32)currentDirectory, currentDir, 128);
        OSReport("Warning: DVDOpenDir(): file '%s' was not found under %s.\n",
                 dirName, currentDir);
        return FALSE;
    }

    if (!entryIsDir(entry)) {
        return FALSE;
    }

    dir->entryNum = (u32)entry;
    dir->location = (u32)entry + 1;
    dir->next = nextDir(entry);

    return TRUE;
}

BOOL DVDReadDir(DVDDir* dir, DVDDirEntry* dirent) {
    u32 loc = dir->location;

    if ((loc <= dir->entryNum) || (dir->next <= loc)) {
        return FALSE;
    }

    dirent->entryNum = loc;
    dirent->isDir = entryIsDir(loc);
    dirent->name = FstStringStart + stringOff(loc);

    dir->location = entryIsDir(loc) ? nextDir(loc) : (loc + 1);
    return TRUE;
}

BOOL DVDCloseDir(DVDDir* dir) {
    (void)dir;
    return TRUE;
}
