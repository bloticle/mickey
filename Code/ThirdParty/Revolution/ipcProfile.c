typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef long long s64;
typedef unsigned int size_t;

extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int enable);
extern s64 OSGetTime(void);
extern void* memset(void* dst, int val, size_t n);
extern char* strncpy(char* dst, const char* src, size_t n);

#define IPC_PROF_MAX_REQ 96
#define IPC_PROF_PATH_MAX 48

typedef struct {
    u32 cmd;
    s32 result;
    union {
        u32 handle;
        struct {
            u32 fd;
            char* path;
            u32 mode;
        } open;
    } args;
    u32 pad[3];
} IPCRequest;

static u32 IpcNumUnissuedReqs;
static u32 IpcNumPendingReqs;

static IPCRequest IpcReqInfoArray[IPC_PROF_MAX_REQ] = { 0 };
static IPCRequest* IpcReqPtrArray[IPC_PROF_MAX_REQ];
static s64 IpcReqStartTime[IPC_PROF_MAX_REQ];
static char IpcReqPathBuf[128][IPC_PROF_PATH_MAX];
static char IpcOpenPathBuf[IPC_PROF_MAX_REQ][IPC_PROF_PATH_MAX];

static void AddReqInfo(IPCRequest* req);
static void DelReqInfo(IPCRequest* req);

void IPCiProfInit(void) {
    u32 i;
    IpcNumPendingReqs = 0;
    IpcNumUnissuedReqs = 0;
    for (i = 0; i < IPC_PROF_MAX_REQ; i++) {
        IpcReqPtrArray[i] = 0;
        IpcReqStartTime[i] = 0;
    }
    memset(IpcReqPathBuf, 0, sizeof(IpcReqPathBuf));
    memset(IpcOpenPathBuf, 0, sizeof(IpcOpenPathBuf));
    memset(IpcReqInfoArray, 0, sizeof(IpcReqInfoArray));
}

void IPCiProfQueueReq(IPCRequest* req) {
    IpcNumPendingReqs++;
    IpcNumUnissuedReqs++;
    AddReqInfo(req);
}

void IPCiProfAck(void) {
    IpcNumUnissuedReqs--;
}

void IPCiProfReply(IPCRequest* req) {
    IpcNumPendingReqs--;
    DelReqInfo(req);
}

static void AddReqInfo(IPCRequest* req) {
    u32 i;
    int enabled;
    for (i = 0; i < IPC_PROF_MAX_REQ; i++) {
        if (IpcReqPtrArray[i] == 0) {
            enabled = OSDisableInterrupts();
            IpcReqPtrArray[i] = req;
            IpcReqInfoArray[i] = *req;
            IpcReqStartTime[i] = OSGetTime();
            if (IpcReqInfoArray[i].cmd == 1) {
                strncpy(IpcOpenPathBuf[i],
                        (const char*)((u32)IpcReqInfoArray[i].args.open.path + 0x80000000),
                        IPC_PROF_PATH_MAX - 1);
                IpcOpenPathBuf[i][IPC_PROF_PATH_MAX - 1] = '\0';
                IpcReqInfoArray[i].args.open.path = IpcOpenPathBuf[i];
            }
            OSRestoreInterrupts(enabled);
            break;
        }
    }
}

static void DelReqInfo(IPCRequest* req) {
    u32 i;
    int enabled;
    for (i = 0; i < IPC_PROF_MAX_REQ; i++) {
        if (req == IpcReqPtrArray[i] && req->args.handle == IpcReqInfoArray[i].cmd) {
            enabled = OSDisableInterrupts();
            if (IpcReqInfoArray[i].cmd == 1 && req->result >= 0) {
                strncpy(IpcReqPathBuf[req->result], IpcReqInfoArray[i].args.open.path, IPC_PROF_PATH_MAX - 1);
                IpcReqPathBuf[req->result][IPC_PROF_PATH_MAX - 1] = '\0';
                memset(IpcOpenPathBuf[i], 0, IPC_PROF_PATH_MAX);
            }
            if (IpcReqInfoArray[i].cmd == 2) {
                memset(IpcReqPathBuf[IpcReqInfoArray[i].args.handle], 0, IPC_PROF_PATH_MAX);
            }
            IpcReqPtrArray[i] = 0;
            memset(&IpcReqInfoArray[i], 0, sizeof(IPCRequest));
            IpcReqStartTime[i] = 0;
            OSRestoreInterrupts(enabled);
            break;
        }
    }
}
