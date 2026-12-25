// Retain handle at +0 and copy subobject at +4, returning dst.

extern "C" {
struct RefTarget {
    unsigned char pad00[8];
    int refCount;
};

struct HandleWrap4 {
    RefTarget* target;
    unsigned char sub[4];
};

void CopySub4(void* dstSub, const void* srcSub);

HandleWrap4* CopyHandleWrap4(HandleWrap4* dst, const HandleWrap4* src)
{
    RefTarget* t = src->target;
    dst->target = t;
    t->refCount += 1;
    CopySub4(dst->sub, src->sub);
    return dst;
}
}
