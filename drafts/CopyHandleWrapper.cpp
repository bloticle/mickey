// Copy-construct a ref-counted handle wrapper and invoke CopySub(dst + 8, src + 8).

extern "C" {
struct RefTarget {
    unsigned char pad00[8];
    int refCount;
};

struct HandleWrapper {
    RefTarget* target;
    unsigned char pad04[4];
    unsigned char sub[4];
};

void CopySub(void* dstSub, const void* srcSub);

HandleWrapper* CopyHandleWrapper(HandleWrapper* dst, const HandleWrapper* src)
{
    RefTarget* t = src->target;
    dst->target = t;
    t->refCount += 1;
    CopySub(dst->sub, src->sub);
    return dst;
}
}
