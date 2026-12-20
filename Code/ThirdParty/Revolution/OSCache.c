typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
typedef int BOOL;

#define HID0_ICE  0x00008000
#define HID0_DCE  0x00004000
#define HID0_ICFI 0x00000800

#define HID2_LCE  0x10000000
#define HID2_DCHEE 0x00800000
#define HID2_DNCEE 0x00400000
#define HID2_DCMÉE 0x00200000
#define HID2_DQOEE 0x00100000
#define HID2_DCHERR 0x00800000
#define HID2_DNCERR 0x00400000
#define HID2_DCMERR 0x00200000
#define HID2_DQOERR 0x00100000

#define L2CR_L2E  0x80000000
#define L2CR_L2I  0x00200000
#define L2CR_L2IP 0x00000001

#define OS_ERROR_MACHINE_CHECK 1

typedef struct OSContext {
    u8 pad[0x19C];
    u32 srr1;
} OSContext;

typedef void (*OSErrorHandler)(u16 error, OSContext* context, ...);

extern void OSReport(const char* msg, ...);
extern void OSDumpContext(OSContext* context);
extern void PPCHalt(void);
extern u32 PPCMfhid0(void);
extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32 val);
extern u32 PPCMfl2cr(void);
extern void PPCMtl2cr(u32 val);
extern u32 PPCMfmsr(void);
extern void PPCMtmsr(u32 val);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern OSErrorHandler OSSetErrorHandler(u16 error, OSErrorHandler handler);

asm void DCEnable(void) {
    nofralloc
    sync
    mfspr r3, 0x3F0
    ori r3, r3, 0x4000
    mtspr 0x3F0, r3
    blr
}

asm void DCInvalidateRange(register void* addr, register u32 nBytes) {
    nofralloc
    cmplwi nBytes, 0
    blelr
    clrlwi r5, addr, 27
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 31
    srwi nBytes, nBytes, 5
    mtctr nBytes
loop:
    dcbi r0, addr
    addi addr, addr, 32
    bdnz loop
    blr
}

asm void DCFlushRange(register void* addr, register u32 nBytes) {
    nofralloc
    cmplwi nBytes, 0
    blelr
    clrlwi r5, addr, 27
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 31
    srwi nBytes, nBytes, 5
    mtctr nBytes
loop:
    dcbf r0, addr
    addi addr, addr, 32
    bdnz loop
    sc
    blr
}

asm void DCStoreRange(register void* addr, register u32 nBytes) {
    nofralloc
    cmplwi nBytes, 0
    blelr
    clrlwi r5, addr, 27
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 31
    srwi nBytes, nBytes, 5
    mtctr nBytes
loop:
    dcbst r0, addr
    addi addr, addr, 32
    bdnz loop
    sc
    blr
}

asm void DCFlushRangeNoSync(register void* addr, register u32 nBytes) {
    nofralloc
    cmplwi nBytes, 0
    blelr
    clrlwi r5, addr, 27
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 31
    srwi nBytes, nBytes, 5
    mtctr nBytes
loop:
    dcbf r0, addr
    addi addr, addr, 32
    bdnz loop
    blr
}

asm void DCStoreRangeNoSync(register void* addr, register u32 nBytes) {
    nofralloc
    cmplwi nBytes, 0
    blelr
    clrlwi r5, addr, 27
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 31
    srwi nBytes, nBytes, 5
    mtctr nBytes
loop:
    dcbst r0, addr
    addi addr, addr, 32
    bdnz loop
    blr
}

asm void DCZeroRange(register void* addr, register u32 nBytes) {
    nofralloc
    cmplwi nBytes, 0
    blelr
    clrlwi r5, addr, 27
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 31
    srwi nBytes, nBytes, 5
    mtctr nBytes
loop:
    dcbz r0, addr
    addi addr, addr, 32
    bdnz loop
    blr
}

asm void ICInvalidateRange(register void* addr, register u32 nBytes) {
    nofralloc
    cmplwi nBytes, 0
    blelr
    clrlwi r5, addr, 27
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 31
    srwi nBytes, nBytes, 5
    mtctr nBytes
loop:
    icbi r0, addr
    addi addr, addr, 32
    bdnz loop
    sync
    isync
    blr
}

asm void ICFlashInvalidate(void) {
    nofralloc
    mfspr r3, 0x3F0
    ori r3, r3, 0x800
    mtspr 0x3F0, r3
    blr
}

asm void ICEnable(void) {
    nofralloc
    isync
    mfspr r3, 0x3F0
    ori r3, r3, 0x8000
    mtspr 0x3F0, r3
    blr
}

asm void __LCEnable(void) {
    nofralloc
    mfmsr r5
    ori r5, r5, 0x1000
    mtmsr r5

    lis r3, 0x8000
    li r4, 1024
    mtctr r4
loop1:
    dcbt r0, r3
    dcbst r0, r3
    addi r3, r3, 32
    bdnz loop1

    mfspr r4, 0x398
    oris r4, r4, 0x100F
    mtspr 0x398, r4
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop

    lis r3, 0xE000
    ori r3, r3, 2
    mtdbatl 3, r3
    ori r3, r3, 0x01FE
    mtdbatu 3, r3
    isync

    lis r3, 0xE000
    li r6, 512
    mtctr r6
    li r6, 0
loop2:
    dcbz_l r6, r3
    addi r3, r3, 32
    bdnz loop2

    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    blr
}

void LCEnable(void) {
    BOOL enabled = OSDisableInterrupts();
    __LCEnable();
    OSRestoreInterrupts(enabled);
}

asm void LCDisable(void) {
    nofralloc
    lis r3, 0xE000
    li r4, 512
    mtctr r4
loop:
    dcbi r0, r3
    addi r3, r3, 32
    bdnz loop
    mfspr r4, 0x398
    rlwinm r4, r4, 0, 4, 2
    mtspr 0x398, r4
    blr
}

void DMAErrorHandler(u16 error, OSContext* context, ...) {
    u32 hid2 = PPCMfhid2();

    OSReport("Machine check received\n");
    OSReport("HID2 = 0x%x   SRR1 = 0x%x\n", hid2, context->srr1);

    if (!(hid2 & (HID2_DCHERR | HID2_DNCERR | HID2_DCMERR | HID2_DQOERR)) ||
        !(context->srr1 & 0x00200000)) {
        OSReport("Machine check was not DMA/locked cache related\n");
        OSDumpContext(context);
        PPCHalt();
    }

    OSReport("DMAErrorHandler(): An error occurred while processing DMA.\n");
    OSReport("The following errors have been detected and cleared :\n");

    if (hid2 & HID2_DCHERR) {
        OSReport("\t- Requested a locked cache tag that was already in the cache\n");
    }
    if (hid2 & HID2_DNCERR) {
        OSReport("\t- DMA attempted to access normal cache\n");
    }
    if (hid2 & HID2_DCMERR) {
        OSReport("\t- DMA missed in data cache\n");
    }
    if (hid2 & HID2_DQOERR) {
        OSReport("\t- DMA queue overflowed\n");
    }

    PPCMthid2(hid2);
}

void __OSCacheInit(void) {
    if (!(PPCMfhid0() & HID0_ICE)) {
        ICEnable();
    }
    if (!(PPCMfhid0() & HID0_DCE)) {
        DCEnable();
    }
    if (!(PPCMfl2cr() & L2CR_L2E)) {
        u32 msr = PPCMfmsr();
        __sync();
        PPCMtmsr(0x30);
        __sync();
        __sync();
        PPCMtl2cr(PPCMfl2cr() & ~L2CR_L2E);
        __sync();
        __sync();
        PPCMtl2cr(PPCMfl2cr() & ~L2CR_L2E);
        __sync();
        PPCMtl2cr(PPCMfl2cr() | L2CR_L2I);
        while (PPCMfl2cr() & L2CR_L2IP) {
        }
        PPCMtl2cr(PPCMfl2cr() & ~L2CR_L2I);
        while (PPCMfl2cr() & L2CR_L2IP) {
        }
        PPCMtmsr(msr);
        PPCMtl2cr((PPCMfl2cr() | L2CR_L2E) & ~L2CR_L2I);
    }
    OSSetErrorHandler(OS_ERROR_MACHINE_CHECK, DMAErrorHandler);
}
