// Copy-construct Base(dst, src), then copy float@4 and u32@8, return dst.

extern "C" {
struct CopyObjC {
    unsigned int pad00;
    float f4;
    unsigned int w8;
};

void CopyBase(CopyObjC* dst, const CopyObjC* src);

CopyObjC* CopyObjCAndFields(CopyObjC* dst, const CopyObjC* src)
{
    CopyBase(dst, src);
    dst->f4 = src->f4;
    dst->w8 = src->w8;
    return dst;
}
}
