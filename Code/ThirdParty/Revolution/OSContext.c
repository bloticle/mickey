typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
typedef double f64;
typedef int BOOL;

#define NULL ((void*)0)

typedef struct OSContext {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    f64 fpr[32];
    u32 fpscr_pad;
    u32 fpscr;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    u32 psf_pad;
    f64 psf[32];
} OSContext;

typedef u8 __OSException;
typedef void (*__OSExceptionHandler)(__OSException exception, OSContext* context);

#define OS_CONTEXT_STATE_FPUSAVED 0x0001
#define OS_CONTEXT_STATE_EXC      0x0002

#define __OSCurrentContext (*(OSContext**)0x800000D4)
#define __OSFPUContext     (*(OSContext**)0x800000D8)

extern void OSReport(const char* msg, ...);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern __OSExceptionHandler __OSSetExceptionHandler(__OSException exception, __OSExceptionHandler handler);
extern void __OSLoadContext_end(void);
extern void __OSDisableInterrupts_end(void);

static asm void __OSLoadFPUContext(register u32 unused, register OSContext* fpuContext) {
    nofralloc
    lhz r5, 0x1A2(fpuContext)
    clrlwi. r5, r5, 31
    beq exit

    lfd f0, 0x190(fpuContext)
    mtfsf 0xFF, f0

    mfspr r5, 0x398
    rlwinm. r5, r5, 3, 31, 31
    beq load_fprs

    psq_l f0,  0x1C8(fpuContext), 0, 0
    psq_l f1,  0x1D0(fpuContext), 0, 0
    psq_l f2,  0x1D8(fpuContext), 0, 0
    psq_l f3,  0x1E0(fpuContext), 0, 0
    psq_l f4,  0x1E8(fpuContext), 0, 0
    psq_l f5,  0x1F0(fpuContext), 0, 0
    psq_l f6,  0x1F8(fpuContext), 0, 0
    psq_l f7,  0x200(fpuContext), 0, 0
    psq_l f8,  0x208(fpuContext), 0, 0
    psq_l f9,  0x210(fpuContext), 0, 0
    psq_l f10, 0x218(fpuContext), 0, 0
    psq_l f11, 0x220(fpuContext), 0, 0
    psq_l f12, 0x228(fpuContext), 0, 0
    psq_l f13, 0x230(fpuContext), 0, 0
    psq_l f14, 0x238(fpuContext), 0, 0
    psq_l f15, 0x240(fpuContext), 0, 0
    psq_l f16, 0x248(fpuContext), 0, 0
    psq_l f17, 0x250(fpuContext), 0, 0
    psq_l f18, 0x258(fpuContext), 0, 0
    psq_l f19, 0x260(fpuContext), 0, 0
    psq_l f20, 0x268(fpuContext), 0, 0
    psq_l f21, 0x270(fpuContext), 0, 0
    psq_l f22, 0x278(fpuContext), 0, 0
    psq_l f23, 0x280(fpuContext), 0, 0
    psq_l f24, 0x288(fpuContext), 0, 0
    psq_l f25, 0x290(fpuContext), 0, 0
    psq_l f26, 0x298(fpuContext), 0, 0
    psq_l f27, 0x2A0(fpuContext), 0, 0
    psq_l f28, 0x2A8(fpuContext), 0, 0
    psq_l f29, 0x2B0(fpuContext), 0, 0
    psq_l f30, 0x2B8(fpuContext), 0, 0
    psq_l f31, 0x2C0(fpuContext), 0, 0

load_fprs:
    lfd f0,  0x090(fpuContext)
    lfd f1,  0x098(fpuContext)
    lfd f2,  0x0A0(fpuContext)
    lfd f3,  0x0A8(fpuContext)
    lfd f4,  0x0B0(fpuContext)
    lfd f5,  0x0B8(fpuContext)
    lfd f6,  0x0C0(fpuContext)
    lfd f7,  0x0C8(fpuContext)
    lfd f8,  0x0D0(fpuContext)
    lfd f9,  0x0D8(fpuContext)
    lfd f10, 0x0E0(fpuContext)
    lfd f11, 0x0E8(fpuContext)
    lfd f12, 0x0F0(fpuContext)
    lfd f13, 0x0F8(fpuContext)
    lfd f14, 0x100(fpuContext)
    lfd f15, 0x108(fpuContext)
    lfd f16, 0x110(fpuContext)
    lfd f17, 0x118(fpuContext)
    lfd f18, 0x120(fpuContext)
    lfd f19, 0x128(fpuContext)
    lfd f20, 0x130(fpuContext)
    lfd f21, 0x138(fpuContext)
    lfd f22, 0x140(fpuContext)
    lfd f23, 0x148(fpuContext)
    lfd f24, 0x150(fpuContext)
    lfd f25, 0x158(fpuContext)
    lfd f26, 0x160(fpuContext)
    lfd f27, 0x168(fpuContext)
    lfd f28, 0x170(fpuContext)
    lfd f29, 0x178(fpuContext)
    lfd f30, 0x180(fpuContext)
    lfd f31, 0x188(fpuContext)
exit:
    blr
}

static asm void __OSSaveFPUContext(register u32 unused1, register u32 unused2, register OSContext* fpuContext) {
    nofralloc
    lhz r3, 0x1A2(fpuContext)
    ori r3, r3, 1
    sth r3, 0x1A2(fpuContext)

    stfd f0,  0x090(fpuContext)
    stfd f1,  0x098(fpuContext)
    stfd f2,  0x0A0(fpuContext)
    stfd f3,  0x0A8(fpuContext)
    stfd f4,  0x0B0(fpuContext)
    stfd f5,  0x0B8(fpuContext)
    stfd f6,  0x0C0(fpuContext)
    stfd f7,  0x0C8(fpuContext)
    stfd f8,  0x0D0(fpuContext)
    stfd f9,  0x0D8(fpuContext)
    stfd f10, 0x0E0(fpuContext)
    stfd f11, 0x0E8(fpuContext)
    stfd f12, 0x0F0(fpuContext)
    stfd f13, 0x0F8(fpuContext)
    stfd f14, 0x100(fpuContext)
    stfd f15, 0x108(fpuContext)
    stfd f16, 0x110(fpuContext)
    stfd f17, 0x118(fpuContext)
    stfd f18, 0x120(fpuContext)
    stfd f19, 0x128(fpuContext)
    stfd f20, 0x130(fpuContext)
    stfd f21, 0x138(fpuContext)
    stfd f22, 0x140(fpuContext)
    stfd f23, 0x148(fpuContext)
    stfd f24, 0x150(fpuContext)
    stfd f25, 0x158(fpuContext)
    stfd f26, 0x160(fpuContext)
    stfd f27, 0x168(fpuContext)
    stfd f28, 0x170(fpuContext)
    stfd f29, 0x178(fpuContext)
    stfd f30, 0x180(fpuContext)
    stfd f31, 0x188(fpuContext)

    mffs f0
    stfd f0, 0x190(fpuContext)
    lfd f0, 0x090(fpuContext)

    mfspr r3, 0x398
    rlwinm. r3, r3, 3, 31, 31
    beq exit

    psq_st f0,  0x1C8(fpuContext), 0, 0
    psq_st f1,  0x1D0(fpuContext), 0, 0
    psq_st f2,  0x1D8(fpuContext), 0, 0
    psq_st f3,  0x1E0(fpuContext), 0, 0
    psq_st f4,  0x1E8(fpuContext), 0, 0
    psq_st f5,  0x1F0(fpuContext), 0, 0
    psq_st f6,  0x1F8(fpuContext), 0, 0
    psq_st f7,  0x200(fpuContext), 0, 0
    psq_st f8,  0x208(fpuContext), 0, 0
    psq_st f9,  0x210(fpuContext), 0, 0
    psq_st f10, 0x218(fpuContext), 0, 0
    psq_st f11, 0x220(fpuContext), 0, 0
    psq_st f12, 0x228(fpuContext), 0, 0
    psq_st f13, 0x230(fpuContext), 0, 0
    psq_st f14, 0x238(fpuContext), 0, 0
    psq_st f15, 0x240(fpuContext), 0, 0
    psq_st f16, 0x248(fpuContext), 0, 0
    psq_st f17, 0x250(fpuContext), 0, 0
    psq_st f18, 0x258(fpuContext), 0, 0
    psq_st f19, 0x260(fpuContext), 0, 0
    psq_st f20, 0x268(fpuContext), 0, 0
    psq_st f21, 0x270(fpuContext), 0, 0
    psq_st f22, 0x278(fpuContext), 0, 0
    psq_st f23, 0x280(fpuContext), 0, 0
    psq_st f24, 0x288(fpuContext), 0, 0
    psq_st f25, 0x290(fpuContext), 0, 0
    psq_st f26, 0x298(fpuContext), 0, 0
    psq_st f27, 0x2A0(fpuContext), 0, 0
    psq_st f28, 0x2A8(fpuContext), 0, 0
    psq_st f29, 0x2B0(fpuContext), 0, 0
    psq_st f30, 0x2B8(fpuContext), 0, 0
    psq_st f31, 0x2C0(fpuContext), 0, 0
exit:
    blr
}

asm void OSSaveFPUContext(register OSContext* fpuContext) {
    nofralloc
    addi r5, fpuContext, 0
    b __OSSaveFPUContext
}

asm void OSSetCurrentContext(register OSContext* context) {
    nofralloc
    lis r4, 0x8000
    stw context, 0x00D4(r4)
    clrlwi r5, context, 2
    stw r5, 0x00C0(r4)
    lwz r5, 0x00D8(r4)
    cmpw r5, context
    bne disable_fp

    lwz r6, 0x019C(context)
    ori r6, r6, 0x2000
    stw r6, 0x019C(context)
    mfmsr r6
    ori r6, r6, 2
    mtmsr r6
    blr

disable_fp:
    lwz r6, 0x019C(context)
    rlwinm r6, r6, 0, 19, 17
    stw r6, 0x019C(context)
    mfmsr r6
    rlwinm r6, r6, 0, 19, 17
    ori r6, r6, 2
    mtmsr r6
    isync
    blr
}

OSContext* OSGetCurrentContext(void) {
    return __OSCurrentContext;
}

asm u32 OSSaveContext(register OSContext* context) {
    nofralloc
    stmw r13, 0x0034(context)
    mfspr r0, 0x391
    stw r0, 0x01A8(context)
    mfspr r0, 0x392
    stw r0, 0x01AC(context)
    mfspr r0, 0x393
    stw r0, 0x01B0(context)
    mfspr r0, 0x394
    stw r0, 0x01B4(context)
    mfspr r0, 0x395
    stw r0, 0x01B8(context)
    mfspr r0, 0x396
    stw r0, 0x01BC(context)
    mfspr r0, 0x397
    stw r0, 0x01C0(context)
    mfcr r0
    stw r0, 0x0080(context)
    mflr r0
    stw r0, 0x0084(context)
    stw r0, 0x0198(context)
    mfmsr r0
    stw r0, 0x019C(context)
    mfctr r0
    stw r0, 0x0088(context)
    mfxer r0
    stw r0, 0x008C(context)
    stw r1, 0x0004(context)
    stw r2, 0x0008(context)
    li r0, 1
    stw r0, 0x000C(context)
    li r3, 0
    blr
}

asm void OSLoadContext(register OSContext* context) {
    nofralloc
    lis r4, OSDisableInterrupts@ha
    lwz r6, 0x0198(context)
    addi r5, r4, OSDisableInterrupts@l
    cmplw r6, r5
    ble not_in_disable
    lis r4, 0x8059E8EC@ha
    addi r0, r4, 0x8059E8EC@l
    cmplw r6, r0
    bge not_in_disable
    stw r5, 0x0198(context)

not_in_disable:
    lwz r0, 0x0000(context)
    lwz r1, 0x0004(context)
    lwz r2, 0x0008(context)
    lhz r4, 0x01A2(context)
    rlwinm. r5, r4, 0, 30, 30
    beq not_exc
    rlwinm r4, r4, 0, 31, 29
    sth r4, 0x01A2(context)
    lmw r5, 0x0014(context)
    b restore_sprs

not_exc:
    lmw r13, 0x0034(context)

restore_sprs:
    lwz r4, 0x01A8(context)
    mtspr 0x391, r4
    lwz r4, 0x01AC(context)
    mtspr 0x392, r4
    lwz r4, 0x01B0(context)
    mtspr 0x393, r4
    lwz r4, 0x01B4(context)
    mtspr 0x394, r4
    lwz r4, 0x01B8(context)
    mtspr 0x395, r4
    lwz r4, 0x01BC(context)
    mtspr 0x396, r4
    lwz r4, 0x01C0(context)
    mtspr 0x397, r4
    lwz r4, 0x0080(context)
    mtcrf 0xFF, r4
    lwz r4, 0x0084(context)
    mtlr r4
    lwz r4, 0x0088(context)
    mtctr r4
    lwz r4, 0x008C(context)
    mtxer r4
    mfmsr r4
    rlwinm r4, r4, 0, 17, 15
    rlwinm r4, r4, 0, 31, 29
    mtmsr r4
    lwz r4, 0x0198(context)
    mtsrr0 r4
    lwz r4, 0x019C(context)
    mtsrr1 r4
    lwz r4, 0x0010(context)
    lwz r3, 0x000C(context)
    rfi
}

asm u32 OSGetStackPointer(void) {
    nofralloc
    mr r3, r1
    blr
}

asm u32 OSSwitchStack(register u32 newsp) {
    nofralloc
    mflr r0
    mr r5, r1
    stwu r5, -8(r4)
    mr r1, r4
    stw r0, 4(r5)
    mtlr r3
    blrl
    lwz r5, 0(r1)
    lwz r0, 4(r5)
    mtlr r0
    mr r1, r5
    blr
}

asm int OSSwitchFiber(register u32 arg0, register u32 arg1, register u32 arg2, register u32 arg3, register u32 code, register u32 newsp) {
    nofralloc
    mflr r0
    mr r9, r1
    stwu r9, -8(r8)
    mr r1, r8
    stw r0, 4(r9)
    mtlr r7
    blrl
    lwz r5, 0(r1)
    lwz r0, 4(r5)
    mtlr r0
    mr r1, r5
    blr
}

void OSClearContext(OSContext* context) {
    context->mode = 0;
    context->state = 0;
    if (context == __OSFPUContext) {
        __OSFPUContext = NULL;
    }
}

asm void OSInitContext(register OSContext* context, register u32 pc, register u32 sp) {
    nofralloc
    stw pc, 0x0198(context)
    stw sp, 0x0004(context)
    li r11, 0
    ori r11, r11, 0x9032
    stw r11, 0x019C(context)
    li r0, 0
    stw r0, 0x0080(context)
    stw r0, 0x008C(context)
    stw r2, 0x0008(context)
    stw r13, 0x0034(context)
    stw r0, 0x000C(context)
    stw r0, 0x0010(context)
    stw r0, 0x0014(context)
    stw r0, 0x0018(context)
    stw r0, 0x001C(context)
    stw r0, 0x0020(context)
    stw r0, 0x0024(context)
    stw r0, 0x0028(context)
    stw r0, 0x002C(context)
    stw r0, 0x0030(context)
    stw r0, 0x0038(context)
    stw r0, 0x003C(context)
    stw r0, 0x0040(context)
    stw r0, 0x0044(context)
    stw r0, 0x0048(context)
    stw r0, 0x004C(context)
    stw r0, 0x0050(context)
    stw r0, 0x0054(context)
    stw r0, 0x0058(context)
    stw r0, 0x005C(context)
    stw r0, 0x0060(context)
    stw r0, 0x0064(context)
    stw r0, 0x0068(context)
    stw r0, 0x006C(context)
    stw r0, 0x0070(context)
    stw r0, 0x0074(context)
    stw r0, 0x0078(context)
    stw r0, 0x007C(context)
    stw r0, 0x01A4(context)
    stw r0, 0x01A8(context)
    stw r0, 0x01AC(context)
    stw r0, 0x01B0(context)
    stw r0, 0x01B4(context)
    stw r0, 0x01B8(context)
    stw r0, 0x01BC(context)
    stw r0, 0x01C0(context)
    b OSClearContext
}

void OSDumpContext(OSContext* context) {
    u32 i;
    u32* p;
    OSContext* savedContext;

    OSReport("------------------------- Context 0x%08x -------------------------\n", context);

    for (i = 0; i < 16; i++) {
        OSReport("r%-2d  = 0x%08x (%14d)  r%-2d  = 0x%08x (%14d)\n",
                 i, context->gpr[i], context->gpr[i],
                 i + 16, context->gpr[i + 16], context->gpr[i + 16]);
    }

    OSReport("LR   = 0x%08x                   CR   = 0x%08x\n", context->lr, context->cr);
    OSReport("SRR0 = 0x%08x                   SRR1 = 0x%08x\n", context->srr0, context->srr1);

    OSReport("\nGQRs----------\n");
    for (i = 0; i < 4; i++) {
        OSReport("gqr%d = 0x%08x \t gqr%d = 0x%08x\n",
                 i, context->gqr[i], i + 4, context->gqr[i + 4]);
    }

    if (context->state & OS_CONTEXT_STATE_FPUSAVED) {
        OSContext tempContext;
        BOOL enabled = OSDisableInterrupts();

        savedContext = OSGetCurrentContext();
        OSClearContext(&tempContext);
        OSSetCurrentContext(&tempContext);

        OSReport("\n\nFPRs----------\n");
        for (i = 0; i < 32; i += 2) {
            OSReport("fr%d \t= %d \t fr%d \t= %d\n",
                     i, (u32)context->fpr[i], i + 1, (u32)context->fpr[i + 1]);
        }

        OSReport("\n\nPSFs----------\n");
        for (i = 0; i < 32; i += 2) {
            OSReport("ps%d \t= 0x%x \t ps%d \t= 0x%x\n",
                     i, (u32)context->psf[i], i + 1, (u32)context->psf[i + 1]);
        }

        OSClearContext(&tempContext);
        OSSetCurrentContext(savedContext);
        OSRestoreInterrupts(enabled);
    }

    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, p = (u32*)context->gpr[1];
         p != NULL && (u32)p != 0xFFFFFFFF && i++ < 16;
         p = (u32*)*p) {
        OSReport("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
    }
}

static asm void OSSwitchFPUContext(register __OSException exception, register OSContext* context) {
    nofralloc
    mfmsr r5
    ori r5, r5, 0x2000
    mtmsr r5
    isync

    lwz r5, 0x019C(context)
    ori r5, r5, 0x2000
    mtsrr1 r5

    lis r3, 0x8000
    lwz r5, 0x00D8(r3)
    stw context, 0x00D8(r3)

    cmpw r5, context
    beq restore_and_rfi
    cmpwi r5, 0
    beq load_new
    bl __OSSaveFPUContext
load_new:
    bl __OSLoadFPUContext

restore_and_rfi:
    lwz r3, 0x0080(context)
    mtcrf 0xFF, r3
    lwz r3, 0x0084(context)
    mtlr r3
    lwz r3, 0x0198(context)
    mtsrr0 r3
    lwz r3, 0x0088(context)
    mtctr r3
    lwz r3, 0x008C(context)
    mtxer r3
    lhz r3, 0x01A2(context)
    rlwinm r3, r3, 0, 31, 29
    sth r3, 0x01A2(context)
    lwz r5, 0x0014(context)
    lwz r3, 0x000C(context)
    lwz r4, 0x0010(context)
    rfi
}

void __OSContextInit(void) {
    __OSSetExceptionHandler(7, OSSwitchFPUContext);
    __OSFPUContext = NULL;
}
