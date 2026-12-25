// Copy `len` bytes from self->p14 to dst if self->b8 is non-zero.

extern "C" void* memcpy(void* dst, const void* src, unsigned int size);

extern "C" {
struct CopyFlagObj {
    unsigned char pad00[8];
    unsigned char b8;
    unsigned char pad09[0x0B];
    const void* p14;
};

void MemcpyIfFlag8(const CopyFlagObj* self, void* dst, unsigned int len)
{
    if (self->b8 != 0) {
        memcpy(dst, self->p14, len);
    }
}
}
