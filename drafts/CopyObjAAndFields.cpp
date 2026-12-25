// Copy-construct Base(dst, src), copy w4 and u16@8, return dst.

extern "C" {
struct CopyObjA {
    unsigned int pad00;
    unsigned int w4;
    unsigned short h8;
};

void CopyBase(CopyObjA* dst, const CopyObjA* src);

CopyObjA* CopyObjAAndFields(CopyObjA* dst, const CopyObjA* src)
{
    CopyBase(dst, src);
    dst->w4 = src->w4;
    dst->h8 = src->h8;
    return dst;
}
}
