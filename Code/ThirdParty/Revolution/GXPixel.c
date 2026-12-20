#include "gx_types.h"

extern void __GXFlushTextureState(void);

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef u16 GXFogAdjTable[10];

void GXSetFog(u32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    u32 fogclr;
    u32 fog0;
    u32 fog1;
    u32 fog2;
    u32 fog3;
    f32 A;
    f32 B;
    f32 B_mant;
    f32 C;
    f32 a;
    f32 c;
    u32 b_expn;
    u32 b_m;
    u32 a_hex;
    u32 c_hex;
    u32 fsel;
    u32 proj;

    fsel = type & 7;
    proj = (type >> 3) & 1;

    if (proj) {
        if (farz == nearz || endz == startz) {
            a = 0.0f;
            c = 0.0f;
        } else {
            A = 1.0f / (endz - startz);
            a = A * (farz - nearz);
            c = A * (startz - nearz);
        }
    } else {
        if (farz == nearz || endz == startz) {
            A = 0.0f;
            B = 0.5f;
            C = 0.0f;
        } else {
            A = (farz * nearz) / ((farz - nearz) * (endz - startz));
            B = farz / (farz - nearz);
            C = startz / (endz - startz);
        }

        B_mant = B;
        b_expn = 0;
        while (B_mant > 1.0) {
            B_mant *= 0.5f;
            b_expn++;
        }
        while (B_mant > 0.0f && B_mant < 0.5) {
            B_mant *= 2.0f;
            b_expn--;
        }

        a = A / (f32)(1 << (b_expn + 1));
        b_m = (u32)(8388638.0f * B_mant);
        c = C;

        fog1 = 0;
        SET_REG_FIELD(fog1, 24, 0, b_m);
        SET_REG_FIELD(fog1, 8, 24, 0xEF);
        fog2 = 0;
        SET_REG_FIELD(fog2, 5, 0, b_expn + 1);
        SET_REG_FIELD(fog2, 8, 24, 0xF0);
        GX_WRITE_RAS_REG(fog1);
        GX_WRITE_RAS_REG(fog2);
    }

    a_hex = *(u32*)&a;
    c_hex = *(u32*)&c;
    fog0 = 0;
    SET_REG_FIELD(fog0, 11, 0, (a_hex >> 12) & 0x7FF);
    SET_REG_FIELD(fog0, 8, 11, (a_hex >> 23) & 0xFF);
    SET_REG_FIELD(fog0, 1, 19, a_hex >> 31);
    SET_REG_FIELD(fog0, 8, 24, 0xEE);
    fog3 = 0;
    SET_REG_FIELD(fog3, 11, 0, (c_hex >> 12) & 0x7FF);
    SET_REG_FIELD(fog3, 8, 11, (c_hex >> 23) & 0xFF);
    SET_REG_FIELD(fog3, 1, 19, c_hex >> 31);
    SET_REG_FIELD(fog3, 1, 20, proj);
    SET_REG_FIELD(fog3, 3, 21, fsel);
    SET_REG_FIELD(fog3, 8, 24, 0xF1);
    fogclr = 0;
    SET_REG_FIELD(fogclr, 24, 0, (*(u32*)&color) >> 8);
    SET_REG_FIELD(fogclr, 8, 24, 0xF2);
    GX_WRITE_RAS_REG(fog0);
    GX_WRITE_RAS_REG(fog3);
    GX_WRITE_RAS_REG(fogclr);

    __GXData->bpSentNot = 0;
}

void GXSetFogRangeAdj(u8 enable, u16 center, const GXFogAdjTable* table) {
    u32 i;
    u32 range_adj;
    u32 range_c;

    if (enable) {
        for (i = 0; i < 10; i += 2) {
            range_adj = 0;
            SET_REG_FIELD(range_adj, 12, 0, (*table)[i]);
            SET_REG_FIELD(range_adj, 12, 12, (*table)[i + 1]);
            SET_REG_FIELD(range_adj, 8, 24, (i >> 1) + 0xE9);
            GX_WRITE_RAS_REG(range_adj);
        }
    }

    range_c = 0;
    SET_REG_FIELD(range_c, 10, 0, center + 342);
    SET_REG_FIELD(range_c, 1, 10, enable);
    SET_REG_FIELD(range_c, 8, 24, 0xE8);
    GX_WRITE_RAS_REG(range_c);
    __GXData->bpSentNot = 0;
}

void GXSetBlendMode(u32 type, u32 src_factor, u32 dst_factor, u32 op) {
    u32 reg = __GXData->cmode0;
    SET_REG_FIELD(reg, 1, 11, (type == 3));
    SET_REG_FIELD(reg, 1, 0, type);
    SET_REG_FIELD(reg, 1, 1, (type == 2));
    SET_REG_FIELD(reg, 4, 12, op);
    SET_REG_FIELD(reg, 3, 8, src_factor);
    SET_REG_FIELD(reg, 3, 5, dst_factor);
    GX_WRITE_RAS_REG(reg);
    __GXData->cmode0 = reg;
    __GXData->bpSentNot = 0;
}

void GXSetColorUpdate(u8 update_enable) {
    u32 reg = __GXData->cmode0;
    SET_REG_FIELD(reg, 1, 3, update_enable);
    GX_WRITE_RAS_REG(reg);
    __GXData->cmode0 = reg;
    __GXData->bpSentNot = 0;
}

void GXSetAlphaUpdate(u8 update_enable) {
    u32 reg = __GXData->cmode0;
    SET_REG_FIELD(reg, 1, 4, update_enable);
    GX_WRITE_RAS_REG(reg);
    __GXData->cmode0 = reg;
    __GXData->bpSentNot = 0;
}

void GXSetZMode(u8 compare_enable, u32 func, u8 update_enable) {
    u32 reg = __GXData->zmode;
    SET_REG_FIELD(reg, 1, 0, compare_enable);
    SET_REG_FIELD(reg, 3, 1, func);
    SET_REG_FIELD(reg, 1, 4, update_enable);
    GX_WRITE_RAS_REG(reg);
    __GXData->zmode = reg;
    __GXData->bpSentNot = 0;
}

void GXSetZCompLoc(u8 before_tex) {
    SET_REG_FIELD(__GXData->peCtrl, 1, 6, before_tex);
    GX_WRITE_RAS_REG(__GXData->peCtrl);
    __GXData->bpSentNot = 0;
}

void GXSetPixelFmt(u32 pix_fmt, u32 z_fmt) {
    u32 oldPeCtrl;
    u8 aa;
    static u32 p2f[8] = {0, 1, 2, 3, 4, 4, 4, 5};

    oldPeCtrl = __GXData->peCtrl;
    SET_REG_FIELD(__GXData->peCtrl, 3, 0, p2f[pix_fmt]);
    SET_REG_FIELD(__GXData->peCtrl, 3, 3, z_fmt);

    if (oldPeCtrl != __GXData->peCtrl) {
        GX_WRITE_RAS_REG(__GXData->peCtrl);
        if (pix_fmt == 2) {
            aa = 1;
        } else {
            aa = 0;
        }
        SET_REG_FIELD(__GXData->genMode, 1, 9, aa);
        __GXData->dirtyState |= 4;
    }

    if (p2f[pix_fmt] == 4) {
        SET_REG_FIELD(__GXData->cmode1, 2, 9, (pix_fmt - 4) & 3);
        SET_REG_FIELD(__GXData->cmode1, 8, 24, 0x42);
        GX_WRITE_RAS_REG(__GXData->cmode1);
    }

    __GXData->bpSentNot = 0;
}

void GXSetDither(u8 dither) {
    u32 reg = __GXData->cmode0;
    SET_REG_FIELD(reg, 1, 2, dither);
    GX_WRITE_RAS_REG(reg);
    __GXData->cmode0 = reg;
    __GXData->bpSentNot = 0;
}

void GXSetDstAlpha(u8 enable, u8 alpha) {
    u32 reg = __GXData->cmode1;
    SET_REG_FIELD(reg, 8, 0, alpha);
    SET_REG_FIELD(reg, 1, 8, enable);
    GX_WRITE_RAS_REG(reg);
    __GXData->cmode1 = reg;
    __GXData->bpSentNot = 0;
}

void GXSetFieldMask(u8 odd_mask, u8 even_mask) {
    u32 reg = 0;
    SET_REG_FIELD(reg, 1, 0, even_mask);
    SET_REG_FIELD(reg, 1, 1, odd_mask);
    SET_REG_FIELD(reg, 8, 24, 0x44);
    GX_WRITE_RAS_REG(reg);
    __GXData->bpSentNot = 0;
}

void GXSetFieldMode(u8 field_mode, u8 half_aspect_ratio) {
    SET_REG_FIELD(__GXData->lpSize, 1, 22, half_aspect_ratio);
    GX_WRITE_RAS_REG(__GXData->lpSize);
    __GXFlushTextureState();
    GX_WRITE_RAS_REG(field_mode | 0x68000000);
    __GXFlushTextureState();
}
