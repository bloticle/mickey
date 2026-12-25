// Call virtual slot +0x20 on object with vptr at +4, returning sign-extended 64-bit.

struct Pad4V20 {
    unsigned int pad00;
};

struct Vptr4Slot20 : Pad4V20 {
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual int Slot20(void* a, void* b);
};

extern "C" long long CallVptr4Slot20S64(Vptr4Slot20* self, void* a, void* b)
{
    return (long long)self->Slot20(a, b);
}
