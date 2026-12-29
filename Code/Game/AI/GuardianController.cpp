typedef __vec2x32float__ Pair;
struct Vec4 {
    Pair xy, zw;
} __attribute__((aligned(16)));

struct GuardianController {
    char pad00[0x80];
    Vec4 targetDir;     // +0x80
    char pad90[0x24];
    int state;          // +0xB4
    char padB8[0x8];
    char arcData[1];    // +0xC0
};

extern "C" {
extern const float zero;
extern const float negOne;
void SetDownVectorInternal(void*, const Vec4*);

#ifdef RANGE_GuardianController_SetTargetDir
void GuardianController_SetTargetDir(GuardianController* ctrl, const Vec4* dir) {
    ctrl->targetDir = *dir;
}
#endif

// Draft: 88/88 bytes, needs MWCC ps_merge00 intrinsic/construction for Vec4(0, -1, 0, 0).
#ifdef DRAFT_GuardianController_SetDownVector
void GuardianController_SetDownVector(GuardianController* ctrl) {
    union {
        float f[4];
        Vec4 v;
    } down;
    float z = zero;
    float n = negOne;
    down.f[0] = z;
    down.f[1] = n;
    down.f[2] = z;
    down.f[3] = z;
    SetDownVectorInternal(ctrl->arcData, &down.v);
}
#endif
}
