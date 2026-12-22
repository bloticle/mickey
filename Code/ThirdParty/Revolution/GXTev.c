#include "gx_types.h"

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct GXColorS10 {
    s16 r, g, b, a;
} GXColorS10;

static struct {
    u32 rid;
    u32 val;
} dummy;

static u32 TEVCOpTableST0[5] = {
    0xC008F8AF, 0xC008A89F, 0xC008AC8F, 0xC008FFF8, 0xC008FFFA,
};
static u32 TEVCOpTableST1[5] = {
    0xC008F80F, 0xC008089F, 0xC0080C8F, 0xC008FFF8, 0xC008FFF0,
};
static u32 TEVAOpTableST0[5] = {
    0xC108F2F0, 0xC108FFD0, 0xC108F2F0, 0xC108FFC0, 0xC108FFD0,
};
static u32 TEVAOpTableST1[5] = {
    0xC108F070, 0xC108FF80, 0xC108F070, 0xC108FFC0, 0xC108FF80,
};

void GXSetTevOp(s32 id, u32 mode) {
    u32* ctable;
    u32* atable;
    u32 tevReg;

    if (id == 0) {
        ctable = &TEVCOpTableST0[mode];
        atable = &TEVAOpTableST0[mode];
    } else {
        ctable = &TEVCOpTableST1[mode];
        atable = &TEVAOpTableST1[mode];
    }

    tevReg = __GXData->tevc[id];
    tevReg = (*ctable & 0x00FFFFFF) | (tevReg & 0xFF000000);
    GX_WRITE_RAS_REG(tevReg);
    __GXData->tevc[id] = tevReg;

    tevReg = __GXData->teva[id];
    tevReg = (*atable & 0x00FFFFF0) | (tevReg & 0xFF00000F);
    GX_WRITE_RAS_REG(tevReg);
    __GXData->teva[id] = tevReg;

    __GXData->bpSentNot = 0;
}

void GXSetTevColorIn(s32 stage, u32 a, u32 b, u32 c, u32 d) {
    u32 tevReg = __GXData->tevc[stage];
    SET_REG_FIELD(tevReg, 4, 12, a);
    SET_REG_FIELD(tevReg, 4, 8, b);
    SET_REG_FIELD(tevReg, 4, 4, c);
    SET_REG_FIELD(tevReg, 4, 0, d);
    GX_WRITE_RAS_REG(tevReg);
    __GXData->tevc[stage] = tevReg;
    __GXData->bpSentNot = 0;
}

void GXSetTevAlphaIn(s32 stage, u32 a, u32 b, u32 c, u32 d) {
    u32 tevReg = __GXData->teva[stage];
    SET_REG_FIELD(tevReg, 3, 13, a);
    SET_REG_FIELD(tevReg, 3, 10, b);
    SET_REG_FIELD(tevReg, 3, 7, c);
    SET_REG_FIELD(tevReg, 3, 4, d);
    GX_WRITE_RAS_REG(tevReg);
    __GXData->teva[stage] = tevReg;
    __GXData->bpSentNot = 0;
}

void GXSetTevColorOp(s32 stage, s32 op, u32 bias, u32 scale, u8 clamp, u32 out_reg) {
    u32 tevReg = __GXData->tevc[stage];
    SET_REG_FIELD(tevReg, 1, 18, op & 1);
    if (op <= 1) {
        SET_REG_FIELD(tevReg, 2, 20, scale);
        SET_REG_FIELD(tevReg, 2, 16, bias);
    } else {
        SET_REG_FIELD(tevReg, 2, 20, (op >> 1) & 3);
        SET_REG_FIELD(tevReg, 2, 16, 3);
    }
    SET_REG_FIELD(tevReg, 1, 19, clamp & 0xFF);
    SET_REG_FIELD(tevReg, 2, 22, out_reg);
    GX_WRITE_RAS_REG(tevReg);
    __GXData->tevc[stage] = tevReg;
    __GXData->bpSentNot = 0;
}

void GXSetTevAlphaOp(s32 stage, s32 op, u32 bias, u32 scale, u8 clamp, u32 out_reg) {
    u32 tevReg = __GXData->teva[stage];
    SET_REG_FIELD(tevReg, 1, 18, op & 1);
    if (op <= 1) {
        SET_REG_FIELD(tevReg, 2, 20, scale);
        SET_REG_FIELD(tevReg, 2, 16, bias);
    } else {
        SET_REG_FIELD(tevReg, 2, 20, (op >> 1) & 3);
        SET_REG_FIELD(tevReg, 2, 16, 3);
    }
    SET_REG_FIELD(tevReg, 1, 19, clamp & 0xFF);
    SET_REG_FIELD(tevReg, 2, 22, out_reg);
    GX_WRITE_RAS_REG(tevReg);
    __GXData->teva[stage] = tevReg;
    __GXData->bpSentNot = 0;
}

void GXSetTevColor(s32 id, GXColor color) {
    u32 regRA;
    u32 regBG;
    u32 c = *(u32*)&color;

    regRA = (0xE0 + id * 2) << 24;
    SET_REG_FIELD(regRA, 8, 0, c >> 24);
    SET_REG_FIELD(regRA, 8, 12, c);

    regBG = (0xE1 + id * 2) << 24;
    SET_REG_FIELD(regBG, 8, 0, c >> 8);
    SET_REG_FIELD(regBG, 8, 12, c >> 16);

    GX_WRITE_RAS_REG(regRA);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);

    __GXData->bpSentNot = 0;
}

void GXSetTevColorS10(s32 id, GXColorS10 color) {
    u32 regRA;
    u32 regBG;
    u32 rg = *(u32*)&color.r;
    u32 ba = *(u32*)&color.b;

    regRA = (0xE0 + id * 2) << 24;
    SET_REG_FIELD(regRA, 11, 0, rg >> 16);
    SET_REG_FIELD(regRA, 11, 12, ba);

    regBG = (0xE1 + id * 2) << 24;
    SET_REG_FIELD(regBG, 11, 0, ba >> 16);
    SET_REG_FIELD(regBG, 11, 12, rg);

    GX_WRITE_RAS_REG(regRA);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);
    GX_WRITE_RAS_REG(regBG);

    __GXData->bpSentNot = 0;
}

void GXSetTevKColor(s32 id, GXColor color) {
    u32 regRA;
    u32 regBG;
    u32 c = *(u32*)&color;

    regRA = (0xE0 + id * 2) << 24;
    SET_REG_FIELD(regRA, 8, 0, c >> 24);
    SET_REG_FIELD(regRA, 8, 12, c);
    SET_REG_FIELD(regRA, 4, 20, 8);

    regBG = (0xE1 + id * 2) << 24;
    SET_REG_FIELD(regBG, 8, 0, c >> 8);
    SET_REG_FIELD(regBG, 8, 12, c >> 16);
    SET_REG_FIELD(regBG, 4, 20, 8);

    GX_WRITE_RAS_REG(regRA);
    GX_WRITE_RAS_REG(regBG);

    __GXData->bpSentNot = 0;
}

void GXSetTevKColorSel(u32 stage, u32 sel) {
    u32* Kreg;

    Kreg = &__GXData->tevKsel[stage >> 1];
    if (stage & 1) {
        SET_REG_FIELD(*Kreg, 5, 14, sel);
    } else {
        SET_REG_FIELD(*Kreg, 5, 4, sel);
    }
    GX_WRITE_RAS_REG(*Kreg);
    __GXData->bpSentNot = 0;
}

void GXSetTevKAlphaSel(u32 stage, u32 sel) {
    u32* Kreg;

    Kreg = &__GXData->tevKsel[stage >> 1];
    if (stage & 1) {
        SET_REG_FIELD(*Kreg, 5, 19, sel);
    } else {
        SET_REG_FIELD(*Kreg, 5, 9, sel);
    }
    GX_WRITE_RAS_REG(*Kreg);
    __GXData->bpSentNot = 0;
}

void GXSetTevSwapMode(s32 stage, u32 ras_sel, u32 tex_sel) {
    SET_REG_FIELD(__GXData->teva[stage], 2, 0, ras_sel);
    SET_REG_FIELD(__GXData->teva[stage], 2, 2, tex_sel);
    GX_WRITE_RAS_REG(__GXData->teva[stage]);
    __GXData->bpSentNot = 0;
}

void GXSetTevSwapModeTable(u32 table, u32 red, u32 green, u32 blue, u32 alpha) {
    u32* Kreg;

    Kreg = &__GXData->tevKsel[table << 1];
    SET_REG_FIELD(*Kreg, 2, 0, red);
    SET_REG_FIELD(*Kreg, 2, 2, green);
    GX_WRITE_RAS_REG(*Kreg);

    Kreg = &__GXData->tevKsel[(table << 1) + 1];
    SET_REG_FIELD(*Kreg, 2, 0, blue);
    SET_REG_FIELD(*Kreg, 2, 2, alpha);
    GX_WRITE_RAS_REG(*Kreg);

    __GXData->bpSentNot = 0;
}

void GXSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1) {
    u32 reg = 0xF3000000;
    SET_REG_FIELD(reg, 8, 0, ref0);
    SET_REG_FIELD(reg, 8, 8, ref1);
    SET_REG_FIELD(reg, 3, 16, comp0);
    SET_REG_FIELD(reg, 3, 19, comp1);
    SET_REG_FIELD(reg, 2, 22, op);
    GX_WRITE_RAS_REG(reg);
    __GXData->bpSentNot = 0;
}

void GXSetZTexture(u32 op, s32 fmt, u32 bias) {
    u32 zenv0;
    u32 zenv1;
    u32 type;

    zenv0 = 0;
    SET_REG_FIELD(zenv0, 24, 0, bias);
    SET_REG_FIELD(zenv0, 8, 24, 0xF4);

    zenv1 = 0;
    switch (fmt) {
    case 0x11:
        type = 0;
        break;
    case 0x13:
        type = 1;
        break;
    case 0x16:
        type = 2;
        break;
    default:
        type = 2;
        break;
    }

    SET_REG_FIELD(zenv1, 2, 0, type);
    SET_REG_FIELD(zenv1, 2, 2, op);
    SET_REG_FIELD(zenv1, 8, 24, 0xF5);

    GX_WRITE_RAS_REG(zenv0);
    GX_WRITE_RAS_REG(zenv1);
    __GXData->bpSentNot = 0;
}

void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color) {
    static int c2r[10] = {0, 1, 0, 1, 0, 1, 7, 5, 6, 0};
    u32* ptref;
    u32 tmap;
    u32 tcoord;
    u32 enable;

    ptref = &__GXData->tref[stage / 2];
    __GXData->texmapId[stage] = map;

    tmap = map & ~0x100;
    tmap = (tmap >= 8) ? 0 : tmap;

    if (coord >= 8) {
        tcoord = 0;
        __GXData->tevTcEnab &= ~(1 << stage);
    } else {
        tcoord = coord;
        __GXData->tevTcEnab |= (1 << stage);
    }

    if (stage & 1) {
        SET_REG_FIELD(*ptref, 3, 12, tmap);
        SET_REG_FIELD(*ptref, 3, 15, tcoord);
        SET_REG_FIELD(*ptref, 3, 19, (color == 0xFF) ? 7 : c2r[color]);
        enable = (map != 0xFF) && !(map & 0x100);
        SET_REG_FIELD(*ptref, 1, 18, enable);
    } else {
        SET_REG_FIELD(*ptref, 3, 0, tmap);
        SET_REG_FIELD(*ptref, 3, 3, tcoord);
        SET_REG_FIELD(*ptref, 3, 7, (color == 0xFF) ? 7 : c2r[color]);
        enable = (map != 0xFF) && !(map & 0x100);
        SET_REG_FIELD(*ptref, 1, 6, enable);
    }

    GX_WRITE_RAS_REG(*ptref);
    __GXData->bpSentNot = 0;
    __GXData->dirtyState |= 1;
}

void GXSetNumTevStages(u8 nStages) {
    SET_REG_FIELD(__GXData->genMode, 4, 10, nStages - 1);
    __GXData->dirtyState |= 4;
}
