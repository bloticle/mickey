// Reallocate an array of 8-byte elements forwarding oldBuf, newCap * 8, and *align.

extern "C" {
void* ReallocMem(void* oldBuf, unsigned int bytes, const unsigned int* align);

void* ReallocArray8(void* /*alloc*/, void* oldBuf, int /*oldCap*/, unsigned int newCap,
                    const unsigned int* align)
{
    unsigned int aligned = *align;
    return ReallocMem(oldBuf, newCap << 3, &aligned);
}
}
