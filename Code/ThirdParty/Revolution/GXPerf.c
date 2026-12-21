#include "gx_types.h"

extern volatile u16* __cpReg;

typedef enum _GXPerf0 {
    GX_PERF0_VERTICES = 0,
    GX_PERF0_CLIP_VTX = 1,
    GX_PERF0_CLIP_CLKS = 2,
    GX_PERF0_XF_WAIT_IN = 3,
    GX_PERF0_XF_WAIT_OUT = 4,
    GX_PERF0_XF_XFRM_CLKS = 5,
    GX_PERF0_XF_LIT_CLKS = 6,
    GX_PERF0_XF_BOT_CLKS = 7,
    GX_PERF0_XF_REGLD_CLKS = 8,
    GX_PERF0_XF_REGRD_CLKS = 9,
    GX_PERF0_CLIP_RATIO = 10,
    GX_PERF0_TRIANGLES = 11,
    GX_PERF0_TRIANGLES_CULLED = 12,
    GX_PERF0_TRIANGLES_PASSED = 13,
    GX_PERF0_TRIANGLES_SCISSORED = 14,
    GX_PERF0_TRIANGLES_0TEX = 15,
    GX_PERF0_TRIANGLES_1TEX = 16,
    GX_PERF0_TRIANGLES_2TEX = 17,
    GX_PERF0_TRIANGLES_3TEX = 18,
    GX_PERF0_TRIANGLES_4TEX = 19,
    GX_PERF0_TRIANGLES_5TEX = 20,
    GX_PERF0_TRIANGLES_6TEX = 21,
    GX_PERF0_TRIANGLES_7TEX = 22,
    GX_PERF0_TRIANGLES_8TEX = 23,
    GX_PERF0_TRIANGLES_0CLR = 24,
    GX_PERF0_TRIANGLES_1CLR = 25,
    GX_PERF0_TRIANGLES_2CLR = 26,
    GX_PERF0_QUAD_0CVG = 27,
    GX_PERF0_QUAD_NON0CVG = 28,
    GX_PERF0_QUAD_1CVG = 29,
    GX_PERF0_QUAD_2CVG = 30,
    GX_PERF0_QUAD_3CVG = 31,
    GX_PERF0_QUAD_4CVG = 32,
    GX_PERF0_AVG_QUAD_CNT = 33,
    GX_PERF0_CLOCKS = 34,
    GX_PERF0_NONE = 35
} GXPerf0;

typedef enum _GXPerf1 {
    GX_PERF1_TEXELS = 0,
    GX_PERF1_TX_IDLE = 1,
    GX_PERF1_TX_REGS = 2,
    GX_PERF1_TX_MEMSTALL = 3,
    GX_PERF1_TC_CHECK1_2 = 4,
    GX_PERF1_TC_CHECK3_4 = 5,
    GX_PERF1_TC_CHECK5_6 = 6,
    GX_PERF1_TC_CHECK7_8 = 7,
    GX_PERF1_TC_MISS = 8,
    GX_PERF1_VC_ELEMQ_FULL = 9,
    GX_PERF1_VC_MISSQ_FULL = 10,
    GX_PERF1_VC_MEMREQ_FULL = 11,
    GX_PERF1_VC_STATUS7 = 12,
    GX_PERF1_VC_MISSREP_FULL = 13,
    GX_PERF1_VC_STREAMBUF_LOW = 14,
    GX_PERF1_VC_ALL_STALLS = 15,
    GX_PERF1_VERTICES = 16,
    GX_PERF1_FIFO_REQ = 17,
    GX_PERF1_CALL_REQ = 18,
    GX_PERF1_VC_MISS_REQ = 19,
    GX_PERF1_CP_ALL_REQ = 20,
    GX_PERF1_CLOCKS = 21,
    GX_PERF1_NONE = 22
} GXPerf1;

/* Extra GXData fields used by GXPerf.c */
typedef struct GXDataPerf {
    u8 pad0[0x002];
    u16 bpSentNot;       // 0x002
    u8 pad1[0x5E8];
    GXPerf0 perf0;       // 0x5EC
    GXPerf1 perf1;       // 0x5F0
    u32 perfSel;         // 0x5F4
} GXDataPerf;

#define GX_DATA ((GXDataPerf*)__GXData)

#define GX_WRITE_CP_REG(addr, val) \
    do {                           \
        GX_WRITE_U8(0x08);         \
        GX_WRITE_U8((addr));       \
        GX_WRITE_U32((val));       \
    } while (0)

#define GX_WRITE_SOME_REG(val) \
    do {                       \
        GX_WRITE_U8(0x10);     \
        GX_WRITE_U32(0x1006);  \
        GX_WRITE_U32((val));   \
    } while (0)

static inline u32 __GXReadCPCounterU32(u32 regAddrL, u32 regAddrH) {
    u32 ctrL;
    u32 ctrH0;
    u32 ctrH1;

    ctrH0 = __cpReg[regAddrH];
    do {
        ctrH1 = ctrH0;
        ctrL = __cpReg[regAddrL];
        ctrH0 = __cpReg[regAddrH];
    } while (ctrH0 != ctrH1);

    return (ctrH0 << 16) | ctrL;
}

#define CP_GET_COUNTER(idx, dst)       \
    ((dst) = __GXReadCPCounterU32((idx), (idx) + 1))

#define GX_GET_CP_COUNTER(dst, lo, hi) \
    do {                               \
        u32 _h0, _h1, _l;              \
        _h0 = __cpReg[(hi)];           \
        do {                           \
            _h1 = _h0;                 \
            _l = __cpReg[(lo)];        \
            _h0 = __cpReg[(hi)];       \
        } while (_h0 != _h1);          \
        (dst) = (_h0 << 16) | _l;      \
    } while (0)

static inline u32 ReadCPCounter32(u32 regAddrL, u32 regAddrH) {
    u32 h0, h1, l;
    h0 = __cpReg[regAddrH];
    do {
        h1 = h0;
        l = __cpReg[regAddrL];
        h0 = __cpReg[regAddrH];
    } while (h0 != h1);
    return (h0 << 16) | l;
}

#define GX_READ_CP_CTR(out, addrL, addrH) ((out) = ReadCPCounter32((addrL), (addrH)))

void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1) {
    u32 reg;

    switch (GX_DATA->perf0) {
    case GX_PERF0_VERTICES:
    case GX_PERF0_CLIP_VTX:
    case GX_PERF0_CLIP_CLKS:
    case GX_PERF0_XF_WAIT_IN:
    case GX_PERF0_XF_WAIT_OUT:
    case GX_PERF0_XF_XFRM_CLKS:
    case GX_PERF0_XF_LIT_CLKS:
    case GX_PERF0_XF_BOT_CLKS:
    case GX_PERF0_XF_REGLD_CLKS:
    case GX_PERF0_XF_REGRD_CLKS:
    case GX_PERF0_CLIP_RATIO:
    case GX_PERF0_CLOCKS:
        reg = 0;
        GX_WRITE_SOME_REG(reg);
        break;
    case GX_PERF0_TRIANGLES:
    case GX_PERF0_TRIANGLES_CULLED:
    case GX_PERF0_TRIANGLES_PASSED:
    case GX_PERF0_TRIANGLES_SCISSORED:
    case GX_PERF0_TRIANGLES_0TEX:
    case GX_PERF0_TRIANGLES_1TEX:
    case GX_PERF0_TRIANGLES_2TEX:
    case GX_PERF0_TRIANGLES_3TEX:
    case GX_PERF0_TRIANGLES_4TEX:
    case GX_PERF0_TRIANGLES_5TEX:
    case GX_PERF0_TRIANGLES_6TEX:
    case GX_PERF0_TRIANGLES_7TEX:
    case GX_PERF0_TRIANGLES_8TEX:
    case GX_PERF0_TRIANGLES_0CLR:
    case GX_PERF0_TRIANGLES_1CLR:
    case GX_PERF0_TRIANGLES_2CLR:
        reg = 0x23000000;
        GX_WRITE_RAS_REG(reg);
        break;
    case GX_PERF0_QUAD_0CVG:
    case GX_PERF0_QUAD_NON0CVG:
    case GX_PERF0_QUAD_1CVG:
    case GX_PERF0_QUAD_2CVG:
    case GX_PERF0_QUAD_3CVG:
    case GX_PERF0_QUAD_4CVG:
    case GX_PERF0_AVG_QUAD_CNT:
        reg = 0x24000000;
        GX_WRITE_RAS_REG(reg);
        break;
    case GX_PERF0_NONE:
        break;
    }

    switch (GX_DATA->perf1) {
    case GX_PERF1_TEXELS:
    case GX_PERF1_TX_IDLE:
    case GX_PERF1_TX_REGS:
    case GX_PERF1_TX_MEMSTALL:
    case GX_PERF1_TC_CHECK1_2:
    case GX_PERF1_TC_CHECK3_4:
    case GX_PERF1_TC_CHECK5_6:
    case GX_PERF1_TC_CHECK7_8:
    case GX_PERF1_TC_MISS:
    case GX_PERF1_CLOCKS:
        reg = 0x67000000;
        GX_WRITE_RAS_REG(reg);
        break;
    case GX_PERF1_VC_ELEMQ_FULL:
    case GX_PERF1_VC_MISSQ_FULL:
    case GX_PERF1_VC_MEMREQ_FULL:
    case GX_PERF1_VC_STATUS7:
    case GX_PERF1_VC_MISSREP_FULL:
    case GX_PERF1_VC_STREAMBUF_LOW:
    case GX_PERF1_VC_ALL_STALLS:
    case GX_PERF1_VERTICES:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 0);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_FIFO_REQ:
    case GX_PERF1_CALL_REQ:
    case GX_PERF1_VC_MISS_REQ:
    case GX_PERF1_CP_ALL_REQ:
        __cpReg[3] = 0;
        break;
    case GX_PERF1_NONE:
        break;
    }

    GX_DATA->perf0 = perf0;

    switch (GX_DATA->perf0) {
    case GX_PERF0_VERTICES:
        GX_WRITE_SOME_REG(0x273);
        break;
    case GX_PERF0_CLIP_VTX:
        GX_WRITE_SOME_REG(0x14A);
        break;
    case GX_PERF0_CLIP_CLKS:
        GX_WRITE_SOME_REG(0x16B);
        break;
    case GX_PERF0_XF_WAIT_IN:
        GX_WRITE_SOME_REG(0x084);
        break;
    case GX_PERF0_XF_WAIT_OUT:
        GX_WRITE_SOME_REG(0x0C6);
        break;
    case GX_PERF0_XF_XFRM_CLKS:
        GX_WRITE_SOME_REG(0x210);
        break;
    case GX_PERF0_XF_LIT_CLKS:
        GX_WRITE_SOME_REG(0x252);
        break;
    case GX_PERF0_XF_BOT_CLKS:
        GX_WRITE_SOME_REG(0x231);
        break;
    case GX_PERF0_XF_REGLD_CLKS:
        GX_WRITE_SOME_REG(0x1AD);
        break;
    case GX_PERF0_XF_REGRD_CLKS:
        GX_WRITE_SOME_REG(0x1CE);
        break;
    case GX_PERF0_CLOCKS:
        GX_WRITE_SOME_REG(0x021);
        break;
    case GX_PERF0_CLIP_RATIO:
        GX_WRITE_SOME_REG(0x153);
        break;
    case GX_PERF0_TRIANGLES:
        GX_WRITE_RAS_REG(0x2300AE7F);
        break;
    case GX_PERF0_TRIANGLES_CULLED:
        GX_WRITE_RAS_REG(0x23008E7F);
        break;
    case GX_PERF0_TRIANGLES_PASSED:
        GX_WRITE_RAS_REG(0x23009E7F);
        break;
    case GX_PERF0_TRIANGLES_SCISSORED:
        GX_WRITE_RAS_REG(0x23001E7F);
        break;
    case GX_PERF0_TRIANGLES_0TEX:
        GX_WRITE_RAS_REG(0x2300AC3F);
        break;
    case GX_PERF0_TRIANGLES_1TEX:
        GX_WRITE_RAS_REG(0x2300AC7F);
        break;
    case GX_PERF0_TRIANGLES_2TEX:
        GX_WRITE_RAS_REG(0x2300ACBF);
        break;
    case GX_PERF0_TRIANGLES_3TEX:
        GX_WRITE_RAS_REG(0x2300ACFF);
        break;
    case GX_PERF0_TRIANGLES_4TEX:
        GX_WRITE_RAS_REG(0x2300AD3F);
        break;
    case GX_PERF0_TRIANGLES_5TEX:
        GX_WRITE_RAS_REG(0x2300AD7F);
        break;
    case GX_PERF0_TRIANGLES_6TEX:
        GX_WRITE_RAS_REG(0x2300ADBF);
        break;
    case GX_PERF0_TRIANGLES_7TEX:
        GX_WRITE_RAS_REG(0x2300ADFF);
        break;
    case GX_PERF0_TRIANGLES_8TEX:
        GX_WRITE_RAS_REG(0x2300AE3F);
        break;
    case GX_PERF0_TRIANGLES_0CLR:
        GX_WRITE_RAS_REG(0x2300A27F);
        break;
    case GX_PERF0_TRIANGLES_1CLR:
        GX_WRITE_RAS_REG(0x2300A67F);
        break;
    case GX_PERF0_TRIANGLES_2CLR:
        GX_WRITE_RAS_REG(0x2300AA7F);
        break;
    case GX_PERF0_QUAD_0CVG:
        GX_WRITE_RAS_REG(0x2402C0C6);
        break;
    case GX_PERF0_QUAD_NON0CVG:
        GX_WRITE_RAS_REG(0x2402C16B);
        break;
    case GX_PERF0_QUAD_1CVG:
        GX_WRITE_RAS_REG(0x2402C0E7);
        break;
    case GX_PERF0_QUAD_2CVG:
        GX_WRITE_RAS_REG(0x2402C108);
        break;
    case GX_PERF0_QUAD_3CVG:
        GX_WRITE_RAS_REG(0x2402C129);
        break;
    case GX_PERF0_QUAD_4CVG:
        GX_WRITE_RAS_REG(0x2402C14A);
        break;
    case GX_PERF0_AVG_QUAD_CNT:
        GX_WRITE_RAS_REG(0x2402C1AD);
        break;
    case GX_PERF0_NONE:
        break;
    }

    GX_DATA->perf1 = perf1;

    switch (GX_DATA->perf1) {
    case GX_PERF1_TEXELS:
        GX_WRITE_RAS_REG(0x67000042);
        break;
    case GX_PERF1_TX_IDLE:
        GX_WRITE_RAS_REG(0x67000084);
        break;
    case GX_PERF1_TX_REGS:
        GX_WRITE_RAS_REG(0x67000063);
        break;
    case GX_PERF1_TX_MEMSTALL:
        GX_WRITE_RAS_REG(0x67000129);
        break;
    case GX_PERF1_TC_MISS:
        GX_WRITE_RAS_REG(0x67000252);
        break;
    case GX_PERF1_CLOCKS:
        GX_WRITE_RAS_REG(0x67000021);
        break;
    case GX_PERF1_TC_CHECK1_2:
        GX_WRITE_RAS_REG(0x6700014B);
        break;
    case GX_PERF1_TC_CHECK3_4:
        GX_WRITE_RAS_REG(0x6700018D);
        break;
    case GX_PERF1_TC_CHECK5_6:
        GX_WRITE_RAS_REG(0x670001CF);
        break;
    case GX_PERF1_TC_CHECK7_8:
        GX_WRITE_RAS_REG(0x67000211);
        break;
    case GX_PERF1_VC_ELEMQ_FULL:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 2);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_VC_MISSQ_FULL:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 3);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_VC_MEMREQ_FULL:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 4);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_VC_STATUS7:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 5);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_VC_MISSREP_FULL:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 6);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_VC_STREAMBUF_LOW:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 7);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_VC_ALL_STALLS:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 9);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_VERTICES:
        SET_REG_FIELD(GX_DATA->perfSel, 4, 4, 8);
        GX_WRITE_CP_REG(0x20, GX_DATA->perfSel);
        break;
    case GX_PERF1_FIFO_REQ:
        __cpReg[3] = 2;
        break;
    case GX_PERF1_CALL_REQ:
        __cpReg[3] = 3;
        break;
    case GX_PERF1_VC_MISS_REQ:
        __cpReg[3] = 4;
        break;
    case GX_PERF1_CP_ALL_REQ:
        __cpReg[3] = 5;
        break;
    case GX_PERF1_NONE:
        break;
    }

    GX_DATA->bpSentNot = 0;
}

#pragma scheduling off
void GXReadGPMetric(u32* cnt0, u32* cnt1) {
    u32 tmp0;
    u32 tmp1;
    u32 tmp2;
    u32 tmp3;

    GX_READ_CP_CTR(tmp0, 0x20, 0x21);
    GX_READ_CP_CTR(tmp1, 0x22, 0x23);
    GX_READ_CP_CTR(tmp2, 0x24, 0x25);
    GX_READ_CP_CTR(tmp3, 0x26, 0x27);

    switch (GX_DATA->perf0) {
    case GX_PERF0_CLIP_RATIO:
        *cnt0 = (tmp1 * 1000) / tmp0;
        break;
    case GX_PERF0_VERTICES:
    case GX_PERF0_CLIP_VTX:
    case GX_PERF0_CLIP_CLKS:
    case GX_PERF0_XF_WAIT_IN:
    case GX_PERF0_XF_WAIT_OUT:
    case GX_PERF0_XF_XFRM_CLKS:
    case GX_PERF0_XF_LIT_CLKS:
    case GX_PERF0_XF_BOT_CLKS:
    case GX_PERF0_XF_REGLD_CLKS:
    case GX_PERF0_XF_REGRD_CLKS:
    case GX_PERF0_TRIANGLES:
    case GX_PERF0_TRIANGLES_CULLED:
    case GX_PERF0_TRIANGLES_PASSED:
    case GX_PERF0_TRIANGLES_SCISSORED:
    case GX_PERF0_TRIANGLES_0TEX:
    case GX_PERF0_TRIANGLES_1TEX:
    case GX_PERF0_TRIANGLES_2TEX:
    case GX_PERF0_TRIANGLES_3TEX:
    case GX_PERF0_TRIANGLES_4TEX:
    case GX_PERF0_TRIANGLES_5TEX:
    case GX_PERF0_TRIANGLES_6TEX:
    case GX_PERF0_TRIANGLES_7TEX:
    case GX_PERF0_TRIANGLES_8TEX:
    case GX_PERF0_TRIANGLES_0CLR:
    case GX_PERF0_TRIANGLES_1CLR:
    case GX_PERF0_TRIANGLES_2CLR:
    case GX_PERF0_QUAD_0CVG:
    case GX_PERF0_QUAD_NON0CVG:
    case GX_PERF0_QUAD_1CVG:
    case GX_PERF0_QUAD_2CVG:
    case GX_PERF0_QUAD_3CVG:
    case GX_PERF0_QUAD_4CVG:
    case GX_PERF0_AVG_QUAD_CNT:
    case GX_PERF0_CLOCKS:
        *cnt0 = tmp0;
        break;
    case GX_PERF0_NONE:
        *cnt0 = 0;
        break;
    default:
        *cnt0 = 0;
        break;
    }

    switch (GX_DATA->perf1) {
    case GX_PERF1_TEXELS:
        *cnt1 = tmp3 * 4;
        break;
    case GX_PERF1_TC_CHECK1_2:
        *cnt1 = tmp2 + (tmp3 * 2);
        break;
    case GX_PERF1_TC_CHECK3_4:
        *cnt1 = (tmp2 * 3) + (tmp3 * 4);
        break;
    case GX_PERF1_TC_CHECK5_6:
        *cnt1 = (tmp2 * 5) + (tmp3 * 6);
        break;
    case GX_PERF1_TC_CHECK7_8:
        *cnt1 = (tmp2 * 7) + (tmp3 * 8);
        break;
    case GX_PERF1_TX_IDLE:
    case GX_PERF1_TX_REGS:
    case GX_PERF1_TX_MEMSTALL:
    case GX_PERF1_TC_MISS:
    case GX_PERF1_VC_ELEMQ_FULL:
    case GX_PERF1_VC_MISSQ_FULL:
    case GX_PERF1_VC_MEMREQ_FULL:
    case GX_PERF1_VC_STATUS7:
    case GX_PERF1_VC_MISSREP_FULL:
    case GX_PERF1_VC_STREAMBUF_LOW:
    case GX_PERF1_VC_ALL_STALLS:
    case GX_PERF1_VERTICES:
    case GX_PERF1_CLOCKS:
        *cnt1 = tmp3;
        break;
    case GX_PERF1_FIFO_REQ:
    case GX_PERF1_CALL_REQ:
    case GX_PERF1_VC_MISS_REQ:
    case GX_PERF1_CP_ALL_REQ:
        *cnt1 = tmp2;
        break;
    case GX_PERF1_NONE:
        *cnt1 = 0;
        break;
    default:
        *cnt1 = 0;
        break;
    }
}

#pragma scheduling reset
void GXClearGPMetric(void) {
    __cpReg[2] = 4;
}

void GXReadXfRasMetric(u32* xfWaitIn, u32* xfWaitOut, u32* rasBusy, u32* clocks) {
    GX_READ_CP_CTR(*rasBusy, 0x20, 0x21);
    GX_READ_CP_CTR(*clocks, 0x22, 0x23);
    GX_READ_CP_CTR(*xfWaitIn, 0x24, 0x25);
    GX_READ_CP_CTR(*xfWaitOut, 0x26, 0x27);
}
