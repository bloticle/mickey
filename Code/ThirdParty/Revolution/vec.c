typedef float f32;
typedef struct Vec {
    f32 x, y, z;
} Vec;

#define GQR0 0

static const f32 _half_three[2] = { 0.5f, 3.0f };
#define _half _half_three[0]
#define _three _half_three[1]

asm void PSVECAdd(register const Vec* a, register const Vec* b, register Vec* ab) {
    nofralloc
    psq_l     f2, 0(a), 0, GQR0
    psq_l     f4, 0(b), 0, GQR0
    ps_add    f6, f2, f4
    psq_st    f6, 0(ab), 0, GQR0
    psq_l     f3, 8(a), 1, GQR0
    psq_l     f5, 8(b), 1, GQR0
    ps_add    f7, f3, f5
    psq_st    f7, 8(ab), 1, GQR0
    blr
}

asm void PSVECSubtract(register const Vec* a, register const Vec* b, register Vec* a_b) {
    nofralloc
    psq_l     f2, 0(a), 0, GQR0
    psq_l     f4, 0(b), 0, GQR0
    ps_sub    f6, f2, f4
    psq_st    f6, 0(a_b), 0, GQR0
    psq_l     f3, 8(a), 1, GQR0
    psq_l     f5, 8(b), 1, GQR0
    ps_sub    f7, f3, f5
    psq_st    f7, 8(a_b), 1, GQR0
    blr
}

asm void PSVECScale(register const Vec* src, register Vec* dst, register f32 scale) {
    nofralloc
    psq_l     f0, 0(src), 0, GQR0
    psq_l     f2, 8(src), 1, GQR0
    ps_muls0  f0, f0, scale
    ps_muls0  f1, f2, scale
    psq_st    f0, 0(dst), 0, GQR0
    psq_st    f1, 8(dst), 1, GQR0
    blr
}

asm void PSVECNormalize(register const Vec* src, register Vec* unit) {
    nofralloc
    psq_l     f2, 0(src), 0, GQR0
    psq_l     f3, 8(src), 1, GQR0
    ps_mul    f5, f2, f2
    lfs       f0, _half_three
    lfs       f1, _half_three+4
    ps_madd   f4, f3, f3, f5
    ps_sum0   f4, f4, f3, f5
    frsqrte   f5, f4
    fmuls     f6, f5, f5
    fmuls     f0, f5, f0
    fnmsubs   f6, f6, f4, f1
    fmuls     f5, f6, f0
    ps_muls0  f2, f2, f5
    ps_muls0  f3, f3, f5
    psq_st    f2, 0(unit), 0, GQR0
    psq_st    f3, 8(unit), 1, GQR0
    blr
}

asm f32 PSVECSquareMag(register const Vec* v) {
    nofralloc
    psq_l     f0, 0(v), 0, GQR0
    lfs       f1, 8(v)
    ps_mul    f0, f0, f0
    ps_madd   f1, f1, f1, f0
    ps_sum0   f1, f1, f0, f0
    blr
}

asm f32 PSVECMag(register const Vec* v) {
    nofralloc
    psq_l     f0, 0(v), 0, GQR0
    lfs       f4, _half_three
    ps_mul    f0, f0, f0
    lfs       f1, 8(v)
    fsubs     f2, f4, f4
    ps_madd   f1, f1, f1, f0
    ps_sum0   f1, f1, f0, f0
    fcmpu     cr0, f1, f2
    beqlr
    frsqrte   f0, f1
    lfs       f3, _half_three+4
    fmuls     f2, f0, f0
    fmuls     f0, f0, f4
    fnmsubs   f2, f2, f1, f3
    fmuls     f0, f2, f0
    fmuls     f1, f1, f0
    blr
}

asm f32 PSVECDotProduct(register const Vec* a, register const Vec* b) {
    nofralloc
    psq_l     f2, 4(a), 0, GQR0
    psq_l     f3, 4(b), 0, GQR0
    ps_mul    f2, f2, f3
    psq_l     f5, 0(a), 0, GQR0
    psq_l     f4, 0(b), 0, GQR0
    ps_madd   f3, f5, f4, f2
    ps_sum0   f1, f3, f2, f2
    blr
}

asm void PSVECCrossProduct(register const Vec* a, register const Vec* b, register Vec* axb) {
    nofralloc
    psq_l      f1, 0(b), 0, GQR0
    lfs        f2, 8(a)
    psq_l      f0, 0(a), 0, GQR0
    ps_merge10 f6, f1, f1
    lfs        f3, 8(b)
    ps_mul     f4, f1, f2
    ps_muls0   f7, f1, f0
    ps_msub    f5, f0, f3, f4
    ps_msub    f8, f0, f6, f7
    ps_merge11 f9, f5, f5
    ps_merge01 f10, f5, f8
    psq_st     f9, 0(axb), 1, GQR0
    ps_neg     f10, f10
    psq_st     f10, 4(axb), 0, GQR0
    blr
}
