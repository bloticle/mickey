// Reallocate an array of 12-byte objects, placement-copy-constructing min(oldCount, newCount)
// elements, destroying oldCount elements, freeing the old buffer, and returning the new buffer.

extern "C" {
void* Alloc(void* alloc, int bytes, const unsigned int* align);
void* PlacementNew(int size, void* addr);
void CopyCtor(void* dst, const void* src);
void DestroyElem(void* alloc, void* elem);
void Free(void* alloc, void* ptr);

void* ReallocArray12(void* alloc, char* oldBuf, int oldCount, int newCount, const unsigned int* align)
{
    unsigned int aligned = *align;
    char* newBuf;
    {
        char* src = oldBuf;
        char* dst;
        newBuf = static_cast<char*>(Alloc(alloc, newCount * 12, &aligned));
        dst = newBuf;
        for (int i = 0; i < oldCount && i < newCount; ++i) {
            void* p = PlacementNew(12, dst);
            if (p != 0)
                CopyCtor(p, src);
            dst += 12;
            src += 12;
        }
    }
    char* cur = oldBuf;
    for (int i = 0; i < oldCount; ++i) {
        DestroyElem(alloc, cur);
        cur += 12;
    }
    Free(alloc, oldBuf);
    return newBuf;
}
}
