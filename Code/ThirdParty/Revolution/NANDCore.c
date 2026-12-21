typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;
typedef int BOOL;

#define TRUE 1
#define FALSE 0

typedef enum NANDState {
    NAND_LIB_UNINITIALIZED = 0,
    NAND_LIB_INITIALIZING = 1,
    NAND_LIB_INITIALIZED = 2
} NANDState;

typedef struct OSShutdownFunctionInfo OSShutdownFunctionInfo;
typedef BOOL (*OSShutdownFunction)(BOOL final, u32 event);
struct OSShutdownFunctionInfo {
    OSShutdownFunction func;
    u32 priority;
    OSShutdownFunctionInfo* next;
    OSShutdownFunctionInfo* prev;
};

typedef void (*ISFSCallback)(s32 result, void* ctxt);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSReport(const char* msg, ...);
extern void OSRegisterVersion(const char* version);
extern void OSRegisterShutdownFunction(OSShutdownFunctionInfo* info);
extern s64 OSGetTime(void);

extern u32 strlen(const char* s);
extern char* strcpy(char* dst, const char* src);
extern char* strncpy(char* dst, const char* src, u32 n);
extern int strcmp(const char* s1, const char* s2);
extern int strncmp(const char* s1, const char* s2, u32 n);
extern int sprintf(char* s, const char* fmt, ...);

extern s32 ISFS_OpenLib(void);
extern s32 ISFS_ShutdownAsync(ISFSCallback cb, void* ctxt);
extern s32 ESP_InitLib(void);
extern s32 ESP_CloseLib(void);
extern s32 ESP_GetTitleId(u64* titleId);
extern s32 ESP_GetDataDir(u64 titleId, char* dataDir);

extern BOOL NANDSetAutoErrorMessaging(BOOL flag);
extern void __NANDCallErrorMessageFunc(s32 code);
extern BOOL NANDLoggingAddMessageAsync(void* cb, s32 code, const char* fmt, ...);

static BOOL nandOnShutdown(BOOL final, u32 event);
static void nandShutdownCallback(s32 result, void* ctxt);

static const char* __NANDVersion = "<< RVL_SDK - NAND \trelease build: Dec 11 2009 15:59:08 (0x4302_145) >>";

static NANDState s_libState = NAND_LIB_UNINITIALIZED;
static char s_currentDir[64] __attribute__((aligned(32))) = "/";
static char s_homeDir[64] __attribute__((aligned(32)));
static OSShutdownFunctionInfo s_shutdownFuncInfo = {
    nandOnShutdown,
    255
};

static void nandRemoveTailToken(char* newp, const char* oldp) {
    int i;

    if (oldp[0] == '/' && oldp[1] == '\0') {
        newp[0] = '/';
        newp[1] = '\0';
        return;
    }

    for (i = (int)strlen(oldp) - 1; i >= 0; i--) {
        if (oldp[i] == '/') {
            if (i != 0) {
                strncpy(newp, oldp, (u32)i);
                newp[i] = '\0';
                return;
            } else {
                newp[0] = '/';
                newp[1] = '\0';
                return;
            }
        }
    }
}

static void nandGetHeadToken(char* token, char* newp, const char* oldp) {
    int i;

    for (i = 0; i <= strlen(oldp); i++) {
        if (oldp[i] == '/') {
            strncpy(token, oldp, (u32)i);
            token[i] = '\0';
            if (oldp[i + 1] == '\0') {
                newp[0] = '\0';
            } else {
                strcpy(newp, oldp + i + 1);
            }
            return;
        } else if (oldp[i] == '\0') {
            strncpy(token, oldp, (u32)i);
            token[i] = '\0';
            newp[0] = '\0';
            return;
        }
    }
}

static void nandGetRelativeName(char* name, const char* path) {
    int i;

    if (strcmp("/", path) == 0) {
        strcpy(name, "");
        return;
    }

    for (i = (int)strlen(path) - 1; i >= 0; i--) {
        if (path[i] == '/') {
            break;
        }
    }
    strcpy(name, path + i + 1);
}

void nandConvertPath(char* abs, const char* wd, const char* rel) {
    char token[128];
    char newRel[128];

    if (strlen(rel) == 0) {
        strcpy(abs, wd);
        return;
    }

    nandGetHeadToken(token, newRel, rel);

    if (strcmp(token, ".") == 0) {
        nandConvertPath(abs, wd, newRel);
    } else if (strcmp(token, "..") == 0) {
        char newWd[128];
        nandRemoveTailToken(newWd, wd);
        nandConvertPath(abs, newWd, newRel);
    } else if (token[0] != '\0') {
        char newWd[128];
        if (strcmp(wd, "/") == 0) {
            sprintf(newWd, "/%s", token);
        } else {
            sprintf(newWd, "%s/%s", wd, token);
        }
        nandConvertPath(abs, newWd, newRel);
    } else {
        strcpy(abs, wd);
    }
}

BOOL nandIsRelativePath(const char* path) {
    return path[0] == '/' ? FALSE : TRUE;
}

BOOL nandIsPrivatePath(const char* path) {
    return strncmp(path, "/shared2", 8) == 0 ? TRUE : FALSE;
}

BOOL nandIsUnderPrivatePath(const char* path) {
    if (strncmp(path, "/shared2/", 9) == 0 && path[9] != '\0') {
        return TRUE;
    }
    return FALSE;
}

BOOL nandIsInitialized(void) {
    return s_libState == NAND_LIB_INITIALIZED ? TRUE : FALSE;
}

static void nandReportErrorCode(BOOL result, s32 err) {
    (void)result;
    if (err == -117 || err == -9) {
        __NANDCallErrorMessageFunc(err);
    }
}

s32 nandConvertErrorCode(s32 isfsErr) {
    const s32 errorMap[82] = {
        0, 0,
        -102, -1,
        -103, -4,
        -114, -5,
        -105, -6,
        -116, -15,
        -101, -8,
        -108, -9,
        -109, -10,
        -107, -11,
        -110, -16,
        -106, -12,
        -115, -13,
        -104, -64,
        -111, -14,
        -117, -64,
        -118, -3,
        -119, -128,
        -1, -1,
        -2, -6,
        -3, -64,
        -4, -8,
        -5, -64,
        -6, -12,
        -7, -64,
        -8, -3,
        -9, -64,
        -10, -64,
        -11, -64,
        -12, -5,
        -13, -64,
        -14, -64,
        -15, -64,
        -16, -64,
        -17, -64,
        -18, -64,
        -19, -64,
        -20, -64,
        -21, -64,
        -22, -2,
        -23, -64
    };
    int i = 0;

    if (isfsErr >= 0) {
        return isfsErr;
    }

    for (; i < 82; i += 2) {
        if (isfsErr == errorMap[i]) {
            if (isfsErr == -114 || isfsErr == -116 || isfsErr == -117 ||
                isfsErr == -9 || isfsErr == -12) {
                char buf[128] __attribute__((aligned(64)));
                sprintf(buf, "ISFS error code: %d", isfsErr);
                NANDLoggingAddMessageAsync(nandReportErrorCode, isfsErr, buf);
            }
            if (isfsErr < -23 && isfsErr >= -100) {
                (void)0;
            }
            if (isfsErr == -108 || isfsErr == -107 || isfsErr == -103 ||
                isfsErr == -118 || isfsErr == -8 || isfsErr == -22) {
                __NANDCallErrorMessageFunc(isfsErr);
            }
            return errorMap[i + 1];
        }
    }

    OSReport("CAUTION!  Unexpected error code [%d] was found.\n", isfsErr);
    {
        char buf[128] __attribute__((aligned(64)));
        sprintf(buf, "ISFS unexpected error code: %d", isfsErr);
        NANDLoggingAddMessageAsync(nandReportErrorCode, isfsErr, buf);
    }
    if (isfsErr < -23 && isfsErr >= -100) {
        (void)0;
    }
    return -64;
}

void nandGenerateAbsPath(char* abs, const char* path) {
    if (strlen(path) == 0) {
        strcpy(abs, "");
        return;
    }

    if (nandIsRelativePath(path)) {
        nandConvertPath(abs, s_currentDir, path);
    } else {
        u32 len;
        strcpy(abs, path);
        len = strlen(abs);
        if (len != 0 && abs[len - 1] == '/' && len - 1 != 0) {
            abs[len - 1] = '\0';
        }
    }
}

void nandGetParentDirectory(char* parent, const char* path) {
    int i;

    for (i = (int)strlen(path); i >= 0; i--) {
        if (path[i] == '/') {
            break;
        }
    }

    if (i == 0) {
        strcpy(parent, "/");
    } else {
        strncpy(parent, path, (u32)i);
        parent[i] = '\0';
    }
}

s32 NANDInit(void) {
    BOOL enabled = OSDisableInterrupts();
    s32 result;

    if (s_libState == NAND_LIB_INITIALIZING) {
        OSRestoreInterrupts(enabled);
        return -3;
    } else if (s_libState == NAND_LIB_INITIALIZED) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    s_libState = NAND_LIB_INITIALIZING;
    OSRestoreInterrupts(enabled);

    result = ISFS_OpenLib();
    if (result == 0) {
        u64 titleId;
        result = ESP_InitLib();
        if (result == 0) {
            result = ESP_GetTitleId(&titleId);
        }
        if (result == 0) {
            result = ESP_GetDataDir(titleId, s_homeDir);
        }
        if (result == 0) {
            strcpy(s_currentDir, s_homeDir);
        }
        ESP_CloseLib();

        if (result != 0) {
            OSReport("Failed to set home directory.\n");
        }

        OSRegisterShutdownFunction(&s_shutdownFuncInfo);

        enabled = OSDisableInterrupts();
        s_libState = NAND_LIB_INITIALIZED;
        OSRestoreInterrupts(enabled);

        NANDSetAutoErrorMessaging(TRUE);
        OSRegisterVersion(__NANDVersion);
        return 0;
    } else {
        enabled = OSDisableInterrupts();
        s_libState = NAND_LIB_UNINITIALIZED;
        OSRestoreInterrupts(enabled);
        return nandConvertErrorCode(result);
    }
}

static BOOL nandOnShutdown(BOOL final, u32 event) {
    if (!final) {
        if (event == 2) {
            volatile BOOL done = FALSE;
            s64 start = OSGetTime();
            ISFS_ShutdownAsync(nandShutdownCallback, (void*)&done);
            while ((OSGetTime() - start) / ((*(u32*)0x800000F8) / 4 / 1000) < 500) {
                if (done) {
                    break;
                }
            }
        }
        return TRUE;
    }
    return TRUE;
}

static void nandShutdownCallback(s32 result, void* ctxt) {
    (void)result;
    *(BOOL*)ctxt = TRUE;
}

typedef struct NANDCommandBlock NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock* block);
struct NANDCommandBlock {
    void* userData;
    NANDCallback callback;
    void* fileInfo;
    void* bytes;
    u32 inodes;
    void* status;
    u32 ownerId;
    u16 groupId;
    u8 nextStage;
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
};

extern s32 ISFS_ReadDir(const char* filepath, char* name_list, u32* num);
extern s32 ISFS_ReadDirAsync(const char* filepath, char* name_list, u32* num, ISFSCallback cb, void* ctxt);

static void nandChangeDirCallback(s32 result, void* ctxt);
static void nandGetTypeCallback(s32 result, void* ctxt);

static s32 nandChangeDir(const char* path, NANDCommandBlock* block, BOOL async_flag, BOOL privilege_flag) {
    if (async_flag) {
        nandGenerateAbsPath(block->absPath, path);
        if (!privilege_flag && nandIsPrivatePath(block->absPath)) {
            return -102;
        }
        return ISFS_ReadDirAsync(block->absPath, 0, &block->num, nandChangeDirCallback, block);
    } else {
        u32 num = 0;
        char absPath[64] = "";
        s32 err;
        nandGenerateAbsPath(absPath, path);
        if (!privilege_flag && nandIsPrivatePath(absPath)) {
            return -102;
        }
        err = ISFS_ReadDir(absPath, 0, &num);
        if (err == 0) {
            BOOL enabled = OSDisableInterrupts();
            strcpy(s_currentDir, absPath);
            OSRestoreInterrupts(enabled);
        }
        return err;
    }
}

s32 NANDChangeDir(const char* path) {
    if (!nandIsInitialized()) {
        return -128;
    }
    return nandConvertErrorCode(nandChangeDir(path, 0, FALSE, FALSE));
}

static void nandChangeDirCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    if (result == 0) {
        BOOL enabled = OSDisableInterrupts();
        strcpy(s_currentDir, b->absPath);
        OSRestoreInterrupts(enabled);
    }
    b->callback(nandConvertErrorCode(result), b);
}

s32 NANDGetCurrentDir(char* path) {
    if (!nandIsInitialized()) {
        return -128;
    }
    strcpy(path, s_currentDir);
    return 0;
}

void nandCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    b->callback(nandConvertErrorCode(result), b);
}

static s32 nandGetType(const char* path, u8* type, NANDCommandBlock* block, BOOL async_flag, BOOL privilege_flag) {
    if (strlen(path) == 0) {
        return -101;
    }

    if (async_flag) {
        nandGenerateAbsPath(block->absPath, path);
        if (!privilege_flag && nandIsUnderPrivatePath(block->absPath)) {
            return -102;
        }
        block->type = type;
        return ISFS_ReadDirAsync(block->absPath, 0, &block->num, nandGetTypeCallback, block);
    } else {
        char absPath[64] = "";
        s32 err;
        u32 num;
        nandGenerateAbsPath(absPath, path);
        if (!privilege_flag && nandIsUnderPrivatePath(absPath)) {
            return -102;
        }
        num = 0;
        err = ISFS_ReadDir(absPath, 0, &num);
        if (err == 0 || err == -102) {
            *type = 2;
            err = 0;
        } else if (err == -101) {
            *type = 1;
            err = 0;
        }
        return err;
    }
}

s32 NANDPrivateGetTypeAsync(const char* path, u8* type, NANDCallback cb, NANDCommandBlock* block) {
    if (!nandIsInitialized()) {
        return -128;
    }
    block->callback = cb;
    return nandConvertErrorCode(nandGetType(path, type, block, TRUE, TRUE));
}

static void nandGetTypeCallback(s32 result, void* ctxt) {
    NANDCommandBlock* b = (NANDCommandBlock*)ctxt;
    if (result == 0 || result == -102) {
        *b->type = 2;
        result = 0;
    } else if (result == -101) {
        *b->type = 1;
        result = 0;
    }
    b->callback(nandConvertErrorCode(result), b);
}

const char* nandGetHomeDir(void) {
    return s_homeDir;
}

