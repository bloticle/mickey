typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int BOOL;

extern void OSReport(const char* msg, ...);

#define HID4_H4A 0x80000000
#define HID0_SPD 0x00000200

asm u32 PPCMfmsr(void) {
    nofralloc
    mfmsr r3
    blr
}

asm void PPCMtmsr(register u32 newMSR) {
    nofralloc
    mtmsr newMSR
    blr
}

asm u32 PPCMfhid0(void) {
    nofralloc
    mfspr r3, 0x3F0
    blr
}

asm void PPCMthid0(register u32 newHID0) {
    nofralloc
    mtspr 0x3F0, newHID0
    blr
}

asm u32 PPCMfl2cr(void) {
    nofralloc
    mfspr r3, 0x3F9
    blr
}

asm void PPCMtl2cr(register u32 newL2cr) {
    nofralloc
    mtspr 0x3F9, newL2cr
    blr
}

asm void PPCMtdec(register u32 newDec) {
    nofralloc
    mtspr 0x16, newDec
    blr
}

asm void PPCSync(void) {
    nofralloc
    sc
    blr
}

asm void PPCHalt(void) {
    nofralloc
    sync
loop:
    nop
    li r3, 0
    nop
    b loop
}

asm void PPCMtmmcr0(register u32 newMmcr0) {
    nofralloc
    mtspr 0x3B8, newMmcr0
    blr
}

asm void PPCMtmmcr1(register u32 newMmcr1) {
    nofralloc
    mtspr 0x3BC, newMmcr1
    blr
}

asm void PPCMtpmc1(register u32 newPmc1) {
    nofralloc
    mtspr 0x3B9, newPmc1
    blr
}

asm void PPCMtpmc2(register u32 newPmc2) {
    nofralloc
    mtspr 0x3BA, newPmc2
    blr
}

asm void PPCMtpmc3(register u32 newPmc3) {
    nofralloc
    mtspr 0x3BD, newPmc3
    blr
}

asm void PPCMtpmc4(register u32 newPmc4) {
    nofralloc
    mtspr 0x3BE, newPmc4
    blr
}

asm u32 PPCMffpscr(void) {
    nofralloc
    stwu r1, -0x20(r1)
    stfd f31, 0x18(r1)
    mffs f31
    stfd f31, 0x8(r1)
    lfd f31, 0x18(r1)
    lwz r3, 0xC(r1)
    addi r1, r1, 0x20
    blr
}

asm void PPCMtfpscr(register u32 newFPSCR) {
    nofralloc
    stwu r1, -0x20(r1)
    stfd f31, 0x18(r1)
    li r4, 0
    stw r4, 0x8(r1)
    stw newFPSCR, 0xC(r1)
    lfd f31, 0x8(r1)
    mtfsf 0xFF, f31
    lfd f31, 0x18(r1)
    addi r1, r1, 0x20
    blr
}

asm u32 PPCMfhid2(void) {
    nofralloc
    mfspr r3, 0x398
    blr
}

asm void PPCMthid2(register u32 newHID2) {
    nofralloc
    mtspr 0x398, newHID2
    blr
}

asm u32 PPCMfwpar(void) {
    nofralloc
    sync
    mfspr r3, 0x399
    blr
}

asm void PPCMtwpar(register u32 newWpar) {
    nofralloc
    mtspr 0x399, newWpar
    blr
}

void PPCDisableSpeculation(void) {
    PPCMthid0(PPCMfhid0() | HID0_SPD);
}

asm void PPCSetFpNonIEEEMode(void) {
    nofralloc
    mtfsb1 29
    blr
}

void PPCMthid4(register u32 val) {
    if (val & HID4_H4A) {
        asm {
            mtspr 0x3F3, val
        }
    } else {
        OSReport("H4A should not be cleared because of Broadway errata.\n");
        val |= HID4_H4A;
        asm {
            mtspr 0x3F3, val
        }
    }
}
