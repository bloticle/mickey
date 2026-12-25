// Return self->p28 if non-null, else 0.

extern "C" {
struct Obj28 {
    unsigned char pad00[0x28];
    void* p28;
};

void* GetField28OrNull(const Obj28* self)
{
    void* p = self->p28;
    if (p != 0) {
        return p;
    }
    return 0;
}
}
