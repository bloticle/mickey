typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern void* OSGetIPCBufferHi(void);
extern void* OSGetIPCBufferLo(void);

static void* IPCBufferHi;
static void* IPCBufferLo;
static void* IPCHi;
static void* IPCLo;
static u8 Initialized;

volatile u32 __IPCRegs[4] : 0xCD000000;

void IPCInit(void) {
    if (!Initialized) {
        IPCBufferHi = OSGetIPCBufferHi();
        IPCBufferLo = OSGetIPCBufferLo();
        IPCHi = IPCBufferHi;
        IPCLo = IPCBufferLo;
        Initialized = 1;
    }
}

void IPCReInit(void) {
    Initialized = 0;
    IPCBufferHi = OSGetIPCBufferHi();
    IPCBufferLo = OSGetIPCBufferLo();
    IPCHi = IPCBufferHi;
    IPCLo = IPCBufferLo;
    Initialized = 1;
}

u32 IPCReadReg(s32 regIdx) {
    return __IPCRegs[regIdx];
}

void IPCWriteReg(s32 regIdx, u32 data) {
    __IPCRegs[regIdx] = data;
}

void* IPCGetBufferHi(void) {
    return IPCHi;
}

void* IPCGetBufferLo(void) {
    return IPCLo;
}

void IPCSetBufferLo(void* lo) {
    IPCLo = lo;
}
