#include "gx_types.h"

typedef struct _GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

typedef struct _GXLightObj {
    u32 reserved[3]; // 0x00
    u32 Color;       // 0x0C
    f32 a[3];        // 0x10
    f32 k[3];        // 0x1C
    f32 lpos[3];     // 0x28
    f32 ldir[3];     // 0x34
} GXLightObj;

typedef enum _GXLightID {
    GX_LIGHT0 = 0x001,
    GX_LIGHT1 = 0x002,
    GX_LIGHT2 = 0x004,
    GX_LIGHT3 = 0x008,
    GX_LIGHT4 = 0x010,
    GX_LIGHT5 = 0x020,
    GX_LIGHT6 = 0x040,
    GX_LIGHT7 = 0x080,
    GX_MAX_LIGHT = 0x100,
    GX_LIGHT_NULL = 0x000
} GXLightID;

typedef enum _GXChannelID {
    GX_COLOR0 = 0,
    GX_COLOR1 = 1,
    GX_ALPHA0 = 2,
    GX_ALPHA1 = 3,
    GX_COLOR0A0 = 4,
    GX_COLOR1A1 = 5,
    GX_COLOR_ZERO = 6,
    GX_ALPHA_BUMP = 7,
    GX_ALPHA_BUMPN = 8,
    GX_COLOR_NULL = 0xFF
} GXChannelID;

typedef enum _GXColorSrc {
    GX_SRC_REG = 0,
    GX_SRC_VTX = 1
} GXColorSrc;

typedef enum _GXDiffuseFn {
    GX_DF_NONE = 0,
    GX_DF_SIGN = 1,
    GX_DF_CLAMP = 2
} GXDiffuseFn;

typedef enum _GXAttnFn {
    GX_AF_SPEC = 0,
    GX_AF_SPOT = 1,
    GX_AF_NONE = 2
} GXAttnFn;

typedef u8 GXBool;

extern double sqrt(double x);

static inline f32 sqrtf(f32 x) {
    return (f32)sqrt((double)x);
}

#define GX_LARGE_NUMBER (-1.0e18f)

void GXInitLightAttn(GXLightObj* lt_obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    lt_obj->a[0] = a0;
    lt_obj->a[1] = a1;
    lt_obj->a[2] = a2;
    lt_obj->k[0] = k0;
    lt_obj->k[1] = k1;
    lt_obj->k[2] = k2;
}

void GXInitLightPos(GXLightObj* lt_obj, f32 x, f32 y, f32 z) {
    lt_obj->lpos[0] = x;
    lt_obj->lpos[1] = y;
    lt_obj->lpos[2] = z;
}

void GXInitLightDir(GXLightObj* lt_obj, f32 nx, f32 ny, f32 nz) {
    lt_obj->ldir[0] = -nx;
    lt_obj->ldir[1] = -ny;
    lt_obj->ldir[2] = -nz;
}

/* Dead-stripped in retail link; keeps 0.0f before 1.0f in .sdata2 pool. */
static void GXInitLightAttnA_unused(GXLightObj* lt_obj) {
    lt_obj->lpos[0] = 0.0f;
}

void GXInitSpecularDir(GXLightObj* lt_obj, f32 nx, f32 ny, f32 nz) {
    f32 mag;
    f32 vx;
    f32 vy;
    f32 vz;

    vx = -nx;
    vy = -ny;
    vz = -nz + 1.0f;

    mag = vx * vx + vy * vy + vz * vz;
    if (mag != 0.0f) {
        mag = 1.0f / sqrtf(mag);
    }

    lt_obj->ldir[0] = vx * mag;
    lt_obj->ldir[1] = vy * mag;
    lt_obj->ldir[2] = vz * mag;

    lt_obj->lpos[0] = nx * GX_LARGE_NUMBER;
    lt_obj->lpos[1] = ny * GX_LARGE_NUMBER;
    lt_obj->lpos[2] = nz * GX_LARGE_NUMBER;
}

void GXInitLightColor(GXLightObj* lt_obj, GXColor color) {
    lt_obj->Color = *(u32*)&color;
}

static inline u32 GX_LIGHT_ADDR(GXLightID light) {
    u32 idx = 31 - __cntlzw(light);
    return (idx & 7) << 4;
}

#define GX_WRITE_XF_REG_F(reg, val) GX_WRITE_F32(val)

void GXLoadLightObjImm(const GXLightObj* lt_obj, GXLightID light) {
    u32 addr;
    u32 idx;
    const GXLightObj* obj = lt_obj;

    idx = 31 - __cntlzw(light);
    idx &= 7;
    addr = idx * 0x10 + 0x600;

    GX_WRITE_U8(0x10);
    GX_WRITE_U32(addr | (0xF << 16));

    {
        register const GXLightObj* _obj = obj;
        register volatile void* _wg = &GXWGFifo;
        register u32 color;
        register u32 zero;
        register f32 pf0, pf1, pf2, pf3, pf4, pf5;
        asm volatile {
            lwz color, 12(_obj)
            xor zero, zero, zero
            psq_l pf5, 16(_obj), 0, 0
            psq_l pf4, 24(_obj), 0, 0
            psq_l pf3, 32(_obj), 0, 0
            psq_l pf2, 40(_obj), 0, 0
            psq_l pf1, 48(_obj), 0, 0
            psq_l pf0, 56(_obj), 0, 0
        }
        GX_WRITE_U32(zero);
        GX_WRITE_U32(zero);
        GX_WRITE_U32(zero);
        GX_WRITE_U32(color);
        asm volatile {
            psq_st pf5, 0(_wg), 0, 0
            psq_st pf4, 0(_wg), 0, 0
            psq_st pf3, 0(_wg), 0, 0
            psq_st pf2, 0(_wg), 0, 0
            psq_st pf1, 0(_wg), 0, 0
            psq_st pf0, 0(_wg), 0, 0
        }
    }

    __GXData->bpSentNot = 1;
}

void GXSetChanAmbColor(GXChannelID chan, GXColor amb_color) {
    u32 reg;
    u32 colIdx;

    switch (chan) {
    case GX_COLOR0:
        reg = __GXData->ambColor[0];
        reg = __rlwimi(reg, *(u32*)&amb_color, 0, 0, 23);
        colIdx = 0;
        break;
    case GX_COLOR1:
        reg = __GXData->ambColor[1];
        reg = __rlwimi(reg, *(u32*)&amb_color, 0, 0, 23);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = __GXData->ambColor[0];
        SET_REG_FIELD(reg, 8, 0, amb_color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = __GXData->ambColor[1];
        SET_REG_FIELD(reg, 8, 0, amb_color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        reg = *(u32*)&amb_color;
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        reg = *(u32*)&amb_color;
        colIdx = 1;
        break;
    default:
        return;
    }

    __GXData->dirtyState |= (0x100 << colIdx);
    __GXData->ambColor[colIdx] = reg;
}

void GXSetChanMatColor(GXChannelID chan, GXColor mat_color) {
    u32 reg;
    u32 colIdx;

    switch (chan) {
    case GX_COLOR0:
        reg = __GXData->matColor[0];
        reg = __rlwimi(reg, *(u32*)&mat_color, 0, 0, 23);
        colIdx = 0;
        break;
    case GX_COLOR1:
        reg = __GXData->matColor[1];
        reg = __rlwimi(reg, *(u32*)&mat_color, 0, 0, 23);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = __GXData->matColor[0];
        SET_REG_FIELD(reg, 8, 0, mat_color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = __GXData->matColor[1];
        SET_REG_FIELD(reg, 8, 0, mat_color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        reg = *(u32*)&mat_color;
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        reg = *(u32*)&mat_color;
        colIdx = 1;
        break;
    default:
        return;
    }

    __GXData->dirtyState |= (0x400 << colIdx);
    __GXData->matColor[colIdx] = reg;
}

void GXSetNumChans(u8 nChans) {
    SET_REG_FIELD(__GXData->genMode, 3, 4, nChans);
    __GXData->dirtyState |= 0x01000004;
}

void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb_src, GXColorSrc mat_src,
                   u32 light_mask, GXDiffuseFn diff_fn, GXAttnFn attn_fn) {
    u32 reg;
    u32 idx;

    idx = (u32)chan & 3;
    reg = 0;
    SET_REG_FIELD(reg, 1, 1, enable);
    SET_REG_FIELD(reg, 1, 0, mat_src);
    SET_REG_FIELD(reg, 1, 6, amb_src);
    SET_REG_FIELD(reg, 2, 7, (attn_fn == GX_AF_SPEC) ? GX_DF_NONE : diff_fn);
    SET_REG_FIELD(reg, 1, 9, (attn_fn != GX_AF_NONE));
    SET_REG_FIELD(reg, 1, 10, (attn_fn != GX_AF_SPEC));
    SET_REG_FIELD(reg, 4, 2, light_mask);
    SET_REG_FIELD(reg, 4, 11, (light_mask >> 4));

    __GXData->chanCtrl[idx] = reg;
    __GXData->dirtyState |= (0x1000 << idx);

    if (chan == GX_COLOR0A0) {
        __GXData->chanCtrl[GX_ALPHA0] = reg;
        __GXData->dirtyState |= 0x5000;
    } else if (chan == GX_COLOR1A1) {
        __GXData->chanCtrl[GX_ALPHA1] = reg;
        __GXData->dirtyState |= 0xA000;
    }
}
