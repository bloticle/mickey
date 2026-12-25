// Return self->w0 if p == 0, else *(u32*)(p + self->hA + 4).

extern "C" {
struct OffsetObj {
    unsigned int w0;
    unsigned char pad04[6];
    unsigned short hA;
};

unsigned int ReadWithOptBaseOffset(const OffsetObj* self, const char* p)
{
    if (p == 0) {
        return self->w0;
    }
    return *reinterpret_cast<const unsigned int*>(p + self->hA + 4);
}
}
