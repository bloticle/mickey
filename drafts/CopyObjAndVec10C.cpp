// CopyBase(src, dst), then copy three floats at 0x10C, 0x110, 0x114.

extern "C" {
struct CopyVec10C {
    unsigned char pad00[0x10C];
    float f10C;
    float f110;
    float f114;
};

void CopyBase(const CopyVec10C* src, CopyVec10C* dst);

void CopyObjAndVec10C(const CopyVec10C* src, CopyVec10C* dst)
{
    CopyBase(src, dst);
    dst->f10C = src->f10C;
    dst->f110 = src->f110;
    dst->f114 = src->f114;
}
}
