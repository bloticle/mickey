// Retain (*src->p0), store into dst->p0, copy subobject (dst+4, src->p4), return dst.

extern "C" {
struct RefTarget {
    unsigned char pad00[8];
    int refCount;
};

struct SrcPair {
    RefTarget** p0;
    const void* p4;
};

struct DstWrap {
    RefTarget* p0;
    unsigned char sub4[4];
};

void CopySub4(void* dstSub, const void* srcSub);

DstWrap* CopyHandleFromPair(DstWrap* dst, const SrcPair* src)
{
    RefTarget* t = *src->p0;
    dst->p0 = t;
    t->refCount += 1;
    CopySub4(dst->sub4, src->p4);
    return dst;
}
}
