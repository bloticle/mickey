typedef unsigned int u32;
typedef float f32;
typedef double f64;
typedef f32 Mtx[3][4];
typedef struct Vec {
    f32 x, y, z;
} Vec;

#define GQR0 0

static f32 PSMTXConcat_0_1[2] = { 0.0f, 1.0f };

extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern void PSVECNormalize(const Vec* src, Vec* unit);
extern void PSVECCrossProduct(const Vec* a, const Vec* b, Vec* axb);

void PSMTXIdentity(Mtx m) {
    register f32* rm = (f32*)m;
    register f32 z, o, t1, t2;
    o = 1.0f;
    z = 0.0f;
    asm {
        psq_st     z, 8(rm), 0, 0
        ps_merge10 t2, o, z
        ps_merge01 t1, z, o
        psq_st     z, 24(rm), 0, 0
        psq_st     z, 32(rm), 0, 0
        psq_st     t1, 16(rm), 0, 0
        psq_st     t2, 0(rm), 0, 0
        psq_st     t2, 40(rm), 0, 0
    }
}
asm void PSMTXCopy(register const Mtx src, register Mtx dst) {
    nofralloc
    psq_l   f0, 0(src), 0, GQR0
    psq_st  f0, 0(dst), 0, GQR0
    psq_l   f1, 8(src), 0, GQR0
    psq_st  f1, 8(dst), 0, GQR0
    psq_l   f2, 16(src), 0, GQR0
    psq_st  f2, 16(dst), 0, GQR0
    psq_l   f3, 24(src), 0, GQR0
    psq_st  f3, 24(dst), 0, GQR0
    psq_l   f4, 32(src), 0, GQR0
    psq_st  f4, 32(dst), 0, GQR0
    psq_l   f5, 40(src), 0, GQR0
    psq_st  f5, 40(dst), 0, GQR0
    blr
}

asm void PSMTXConcat(register const Mtx a, register const Mtx b, register Mtx ab) {
    nofralloc
    stwu      r1, -0x40(r1)
    psq_l     f0, 0(a), 0, GQR0
    stfd      f14, 0x08(r1)
    psq_l     f6, 0(b), 0, GQR0
    lis       r6, PSMTXConcat_0_1@ha
    psq_l     f7, 8(b), 0, GQR0
    stfd      f15, 0x10(r1)
    addi      r6, r6, PSMTXConcat_0_1@l
    stfd      f31, 0x28(r1)
    psq_l     f8, 16(b), 0, GQR0
    ps_muls0  f12, f6, f0
    psq_l     f2, 16(a), 0, GQR0
    ps_muls0  f13, f7, f0
    psq_l     f31, 0(r6), 0, GQR0
    ps_muls0  f14, f6, f2
    psq_l     f9, 24(b), 0, GQR0
    ps_muls0  f15, f7, f2
    psq_l     f1, 8(a), 0, GQR0
    ps_madds1 f12, f8, f0, f12
    psq_l     f3, 24(a), 0, GQR0
    ps_madds1 f14, f8, f2, f14
    psq_l     f10, 32(b), 0, GQR0
    ps_madds1 f13, f9, f0, f13
    psq_l     f11, 40(b), 0, GQR0
    ps_madds1 f15, f9, f2, f15
    psq_l     f4, 32(a), 0, GQR0
    psq_l     f5, 40(a), 0, GQR0
    ps_madds0 f12, f10, f1, f12
    ps_madds0 f13, f11, f1, f13
    ps_madds0 f14, f10, f3, f14
    ps_madds0 f15, f11, f3, f15
    psq_st    f12, 0(ab), 0, GQR0
    ps_muls0  f2, f6, f4
    ps_madds1 f13, f31, f1, f13
    ps_muls0  f0, f7, f4
    psq_st    f14, 16(ab), 0, GQR0
    ps_madds1 f15, f31, f3, f15
    psq_st    f13, 8(ab), 0, GQR0
    ps_madds1 f2, f8, f4, f2
    ps_madds1 f0, f9, f4, f0
    ps_madds0 f2, f10, f5, f2
    lfd       f14, 0x08(r1)
    psq_st    f15, 24(ab), 0, GQR0
    ps_madds0 f0, f11, f5, f0
    psq_st    f2, 32(ab), 0, GQR0
    ps_madds1 f0, f31, f5, f0
    lfd       f15, 0x10(r1)
    psq_st    f0, 40(ab), 0, GQR0
    lfd       f31, 0x28(r1)
    addi      r1, r1, 0x40
    blr
}

asm void PSMTXTranspose(register const Mtx src, register Mtx xPose) {
    nofralloc
    psq_l      f1, 0(src), 0, GQR0
    psq_l      f2, 16(src), 0, GQR0
    lfs        f0, 0.0f
    ps_merge00 f4, f1, f2
    psq_l      f3, 8(src), 1, GQR0
    ps_merge11 f5, f1, f2
    psq_l      f2, 24(src), 1, GQR0
    psq_l      f1, 32(src), 0, GQR0
    ps_merge00 f2, f3, f2
    psq_st     f4, 0(xPose), 0, GQR0
    ps_merge00 f4, f1, f0
    lfs        f3, 0x28(src)
    psq_st     f5, 16(xPose), 0, GQR0
    ps_merge10 f5, f1, f0
    stfs       f0, 0x2c(xPose)
    psq_st     f2, 32(xPose), 0, GQR0
    psq_st     f4, 8(xPose), 0, GQR0
    psq_st     f5, 24(xPose), 0, GQR0
    stfs       f3, 0x28(xPose)
    blr
}

asm u32 PSMTXInverse(register const Mtx src, register Mtx inv) {
    nofralloc
    psq_l      f0, 0(src), 1, GQR0
    psq_l      f1, 4(src), 0, GQR0
    psq_l      f2, 16(src), 1, GQR0
    ps_merge10 f6, f1, f0
    psq_l      f3, 20(src), 0, GQR0
    psq_l      f4, 32(src), 1, GQR0
    ps_merge10 f7, f3, f2
    psq_l      f5, 36(src), 0, GQR0
    ps_mul     f11, f3, f6
    ps_merge10 f8, f5, f4
    ps_mul     f13, f5, f7
    ps_msub    f11, f1, f7, f11
    ps_mul     f12, f1, f8
    ps_msub    f13, f3, f8, f13
    ps_mul     f10, f3, f4
    ps_msub    f12, f5, f6, f12
    ps_mul     f7, f0, f13
    ps_mul     f9, f0, f5
    ps_mul     f8, f1, f2
    ps_madd    f7, f2, f12, f7
    ps_sub     f6, f6, f6
    ps_msub    f10, f2, f5, f10
    ps_madd    f7, f4, f11, f7
    ps_msub    f9, f1, f4, f9
    ps_msub    f8, f0, f3, f8
    ps_cmpo0   cr0, f7, f6
    bne        _nonZero
    li         r3, 0
    blr
_nonZero:
    fres       f0, f7
    ps_add     f6, f0, f0
    ps_mul     f5, f7, f0
    ps_nmsub   f0, f0, f5, f6
    lfs        f1, 0x0c(src)
    ps_muls0   f13, f13, f0
    lfs        f2, 0x1c(src)
    ps_muls0   f12, f12, f0
    lfs        f3, 0x2c(src)
    ps_muls0   f11, f11, f0
    ps_merge00 f5, f13, f12
    ps_merge11 f4, f13, f12
    ps_mul     f6, f13, f1
    psq_st     f5, 0(inv), 0, GQR0
    psq_st     f4, 16(inv), 0, GQR0
    ps_muls0   f10, f10, f0
    ps_muls0   f9, f9, f0
    ps_madd    f6, f12, f2, f6
    psq_st     f10, 32(inv), 1, GQR0
    ps_muls0   f8, f8, f0
    ps_nmadd   f6, f11, f3, f6
    psq_st     f9, 36(inv), 1, GQR0
    ps_mul     f7, f10, f1
    ps_merge00 f5, f11, f6
    psq_st     f8, 40(inv), 1, GQR0
    ps_madd    f7, f9, f2, f7
    ps_merge11 f4, f11, f6
    psq_st     f5, 8(inv), 0, GQR0
    ps_nmadd   f7, f8, f3, f7
    psq_st     f4, 24(inv), 0, GQR0
    psq_st     f7, 44(inv), 1, GQR0
    li         r3, 1
    blr
}

void PSMTXRotTrig(Mtx m, char axis, f32 sinA, f32 cosA);

void PSMTXRotRad(Mtx m, char axis, f32 rad) {
    f32 sinA, cosA;
    sinA = (f32)sin(rad);
    cosA = (f32)cos(rad);
    PSMTXRotTrig(m, axis, sinA, cosA);
}

asm void PSMTXRotTrig(register Mtx m, register char axis, register f32 sinA, register f32 cosA) {
    nofralloc
    frsp       f5, sinA
    ori        r0, axis, 0x20
    frsp       f4, cosA
    cmplwi     r0, 'x'
    lfs        f0, 0.0f
    ps_neg     f2, f5
    lfs        f1, 1.0f
    beq        _rotX
    cmplwi     r0, 'y'
    beq        _rotY
    cmplwi     r0, 'z'
    beq        _rotZ
    blr
_rotX:
    ps_merge00 f3, f5, f4
    psq_st     f1, 0(m), 1, GQR0
    ps_merge00 f1, f4, f2
    psq_st     f0, 4(m), 0, GQR0
    psq_st     f0, 12(m), 0, GQR0
    psq_st     f0, 28(m), 0, GQR0
    psq_st     f0, 44(m), 1, GQR0
    psq_st     f3, 36(m), 0, GQR0
    psq_st     f1, 20(m), 0, GQR0
    blr
_rotY:
    ps_merge00 f3, f4, f0
    psq_st     f0, 24(m), 0, GQR0
    ps_merge00 f1, f0, f1
    ps_merge00 f2, f2, f0
    psq_st     f3, 0(m), 0, GQR0
    ps_merge00 f0, f5, f0
    psq_st     f3, 40(m), 0, GQR0
    psq_st     f1, 16(m), 0, GQR0
    psq_st     f0, 8(m), 0, GQR0
    psq_st     f2, 32(m), 0, GQR0
    blr
_rotZ:
    ps_merge00 f3, f5, f4
    psq_st     f0, 8(m), 0, GQR0
    ps_merge00 f2, f4, f2
    ps_merge00 f1, f1, f0
    psq_st     f0, 24(m), 0, GQR0
    psq_st     f0, 32(m), 0, GQR0
    psq_st     f3, 16(m), 0, GQR0
    psq_st     f2, 0(m), 0, GQR0
    psq_st     f1, 40(m), 0, GQR0
    blr
}

asm void PSMTXTrans(register Mtx m, register f32 xT, register f32 yT, register f32 zT) {
    nofralloc
    lfs    f0, 0.0f
    lfs    f4, 1.0f
    stfs   xT, 0x0c(m)
    stfs   yT, 0x1c(m)
    psq_st f0, 4(m), 0, GQR0
    psq_st f0, 32(m), 0, GQR0
    stfs   f0, 0x10(m)
    stfs   f4, 0x14(m)
    stfs   f0, 0x18(m)
    stfs   f4, 0x28(m)
    stfs   zT, 0x2c(m)
    stfs   f4, 0(m)
    blr
}

asm void PSMTXTransApply(register const Mtx src, register Mtx dst, register f32 xT, register f32 yT, register f32 zT) {
    nofralloc
    psq_l   f4, 0(src), 0, GQR0
    frsp    f1, xT
    psq_l   f5, 8(src), 0, GQR0
    frsp    f2, yT
    psq_l   f7, 24(src), 0, GQR0
    frsp    f3, zT
    psq_l   f8, 40(src), 0, GQR0
    psq_st  f4, 0(dst), 0, GQR0
    ps_sum1 f5, f1, f5, f5
    psq_l   f6, 16(src), 0, GQR0
    psq_st  f5, 8(dst), 0, GQR0
    ps_sum1 f7, f2, f7, f7
    psq_l   f9, 32(src), 0, GQR0
    psq_st  f6, 16(dst), 0, GQR0
    ps_sum1 f8, f3, f8, f8
    psq_st  f7, 24(dst), 0, GQR0
    psq_st  f9, 32(dst), 0, GQR0
    psq_st  f8, 40(dst), 0, GQR0
    blr
}

asm void PSMTXScale(register Mtx m, register f32 xS, register f32 yS, register f32 zS) {
    nofralloc
    lfs    f0, 0.0f
    stfs   xS, 0(m)
    psq_st f0, 4(m), 0, GQR0
    psq_st f0, 12(m), 0, GQR0
    stfs   yS, 0x14(m)
    psq_st f0, 24(m), 0, GQR0
    psq_st f0, 32(m), 0, GQR0
    stfs   zS, 0x28(m)
    stfs   f0, 0x2c(m)
    blr
}

void C_MTXLookAt(Mtx m, const Vec* camPos, const Vec* camUp, const Vec* target) {
    Vec vLook, vRight, vUp;

    vLook.x = camPos->x - target->x;
    vLook.y = camPos->y - target->y;
    vLook.z = camPos->z - target->z;
    PSVECNormalize(&vLook, &vLook);

    PSVECCrossProduct(camUp, &vLook, &vRight);
    PSVECNormalize(&vRight, &vRight);

    PSVECCrossProduct(&vLook, &vRight, &vUp);

    m[0][0] = vRight.x;
    m[0][1] = vRight.y;
    m[0][2] = vRight.z;
    m[0][3] = -(camPos->x * vRight.x + camPos->y * vRight.y + camPos->z * vRight.z);

    m[1][0] = vUp.x;
    m[1][1] = vUp.y;
    m[1][2] = vUp.z;
    m[1][3] = -(camPos->x * vUp.x + camPos->y * vUp.y + camPos->z * vUp.z);

    m[2][0] = vLook.x;
    m[2][1] = vLook.y;
    m[2][2] = vLook.z;
    m[2][3] = -(camPos->x * vLook.x + camPos->y * vLook.y + camPos->z * vLook.z);
}

void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = ((2.0f * n) * tmp) * scaleS;
    m[0][1] = 0.0f;
    m[0][2] = (((r + l) * tmp) * scaleS) - transS;
    m[0][3] = 0.0f;

    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = ((2.0f * n) * tmp) * scaleT;
    m[1][2] = (((t + b) * tmp) * scaleT) - transT;
    m[1][3] = 0.0f;

    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}
