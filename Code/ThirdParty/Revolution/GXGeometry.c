#include "gx_types.h"

extern void __GXSetSUTexRegs(void);
extern void __GXUpdateBPMask(void);
extern void __GXSetVCD(void);
extern void __GXSetVAT(void);
extern void __GXCalculateVLim(void);
extern void __GXSetMatrixIndex(u32 matIdxAttr);
extern void __GXSetViewport(void);
extern void __GXSetProjection(void);

#define GX_WRITE_XF_REG_U32(addr, value) \
    do {                                 \
        GX_WRITE_U8(0x10);               \
        GX_WRITE_U32((addr));            \
        GX_WRITE_U32((value));           \
    } while (0)

static inline void __GXSetAmbMat(u32 dirtyFlags) {
    if (dirtyFlags & 0x100) {
        GX_WRITE_XF_REG_U32(0x100A, __GXData->ambColor[0]);
    }
    if (dirtyFlags & 0x200) {
        GX_WRITE_XF_REG_U32(0x100B, __GXData->ambColor[1]);
    }
    if (dirtyFlags & 0x400) {
        GX_WRITE_XF_REG_U32(0x100C, __GXData->matColor[0]);
    }
    if (dirtyFlags & 0x800) {
        GX_WRITE_XF_REG_U32(0x100D, __GXData->matColor[1]);
    }
}

static inline void __GXSetLightChan(s32 dirtyFlags) {
    u32 i;
    u32 bits;
    u32 addr = 0x100E;

    if (dirtyFlags & 0x01000000) {
        u32 reg = (__GXData->genMode >> 4) & 7;
        GX_WRITE_XF_REG_U32(0x1009, reg);
    }

    bits = ((u32)dirtyFlags >> 12) & 0xF;
    {
        GXData* d = __GXData;
        for (i = 0; bits != 0; bits >>= 1, d = (GXData*)((u32*)d + 1)) {
            if (bits & 1) {
                GX_WRITE_XF_REG_U32(addr, d->chanCtrl[i]);
            }
            addr++;
        }
    }
}

static inline void __GXSetTexGen(s32 dirtyFlags) {
    u32 i;
    u32 bits;
    GXData* d;
    u32 addr = 0x1040;

    if (dirtyFlags & 0x02000000) {
        u32 reg = __GXData->genMode & 0xF;
        GX_WRITE_XF_REG_U32(0x103F, reg);
    }

    bits = ((u32)dirtyFlags >> 16) & 0xFF;
    d = __GXData;
    for (i = 0; bits != 0; bits >>= 1) {
        u32 addr2 = addr + 0x10;
        if (bits & 1) {
            GX_WRITE_XF_REG_U32(addr, d->texGenCtrl[i]);
            GX_WRITE_XF_REG_U32(addr2, d->dualTexGenCtrl[i]);
        }
        addr++;
        d = (GXData*)((u32*)d + 1);
    }
}

void __GXSetDirtyState(void) {
    u32 dState = __GXData->dirtyState;

    if (dState & 1) {
        __GXSetSUTexRegs();
    }
    if (dState & 2) {
        __GXUpdateBPMask();
    }
    if (dState & 4) {
        GX_WRITE_RAS_REG(__GXData->genMode);
        __GXData->bpSentNot = 0;
    }
    if (dState & 8) {
        __GXSetVCD();
    }
    if (dState & 0x10) {
        __GXSetVAT();
    }
    if (dState & 0x18) {
        __GXCalculateVLim();
    }

    dState &= 0xFFFFFF00;
    if (dState) {
        u32 dStateLocal;

        dStateLocal = dState & 0x0F00;
        if (dStateLocal) {
            __GXSetAmbMat(dStateLocal);
        }

        dStateLocal = dState & 0x0100F000;
        if (dStateLocal) {
            __GXSetLightChan(dStateLocal);
        }

        dStateLocal = dState & 0x02FF0000;
        if (dStateLocal) {
            __GXSetTexGen(dStateLocal);
        }

        dStateLocal = dState & 0x04000000;
        if (dStateLocal) {
            __GXSetMatrixIndex(0);
            __GXSetMatrixIndex(5);
        }

        dStateLocal = dState & 0x10000000;
        if (dStateLocal) {
            __GXSetViewport();
        }

        dStateLocal = dState & 0x08000000;
        if (dStateLocal) {
            __GXSetProjection();
        }

        __GXData->bpSentNot = 1;
    }

    __GXData->dirtyState = 0;
}

static inline void __GXSendFlushPrim_inline(void) {
    u32 i;
    u32 numU8 = __GXData->vNum * __GXData->vLim;
    u32 numD = numU8;

    GX_WRITE_U8(0x98);
    GX_WRITE_U16(__GXData->vNum);

    for (i = 0; i < numD; i += 4) {
        GX_WRITE_U32(0);
    }

    __GXData->bpSentNot = 1;
}

void GXBegin(u32 type, u32 vtxfmt, u16 nverts) {
    if (__GXData->dirtyState != 0) {
        __GXSetDirtyState();
    }

    if (*(u32*)&__GXData->vNumNot == 0) {
        __GXSendFlushPrim_inline();
    }

    GX_WRITE_U8(vtxfmt | type);
    GX_WRITE_U16(nverts);
}

void __GXSendFlushPrim(void) {
    u32 i;
    u32 numD = __GXData->vNum * __GXData->vLim;
    GX_WRITE_U8(0x98);
    GX_WRITE_U16(__GXData->vNum);
    for (i = 0; i < numD; i += 4) {
        GX_WRITE_U32(0);
    }
    __GXData->bpSentNot = 1;
}

void GXSetLineWidth(u8 width, u32 texOffsets) {
    SET_REG_FIELD(__GXData->lpSize, 8, 0, width);
    SET_REG_FIELD(__GXData->lpSize, 3, 16, texOffsets);
    GX_WRITE_RAS_REG(__GXData->lpSize);
    __GXData->bpSentNot = 0;
}

void GXSetPointSize(u8 pointSize, u32 texOffsets) {
    SET_REG_FIELD(__GXData->lpSize, 8, 8, pointSize);
    SET_REG_FIELD(__GXData->lpSize, 3, 19, texOffsets);
    GX_WRITE_RAS_REG(__GXData->lpSize);
    __GXData->bpSentNot = 0;
}

void GXEnableTexOffsets(u32 coord, u8 line_enable, u8 point_enable) {
    SET_REG_FIELD(__GXData->suTs0[coord], 1, 18, line_enable);
    SET_REG_FIELD(__GXData->suTs0[coord], 1, 19, point_enable);
    GX_WRITE_RAS_REG(__GXData->suTs0[coord]);
    __GXData->bpSentNot = 0;
}

void GXSetCullMode(u32 mode) {
    u32 hwMode = (u32)mode;
    hwMode = (hwMode & 1) << 1 | (hwMode & 2) >> 1;
    SET_REG_FIELD(__GXData->genMode, 2, 14, hwMode);
    __GXData->dirtyState |= 4;
}

void GXSetCoPlanar(u8 enable) {
    SET_REG_FIELD(__GXData->genMode, 1, 19, enable);
    GX_WRITE_RAS_REG(0xFE080000);
    GX_WRITE_RAS_REG(__GXData->genMode);
    __GXData->bpSentNot = 0;
}

void __GXSetGenMode(void) {
    GX_WRITE_RAS_REG(__GXData->genMode);
    __GXData->bpSentNot = 0;
}
