// Forward to virtual slot +0x40 on subobject at +4 and return sign-extended 64-bit.

struct Pad4 {
    unsigned int pad00;
};

struct ObjWithVptr4 : Pad4 {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual int Slot40(void* a, void* b);
};

extern "C" long long CallVtbl4Slot40S64(ObjWithVptr4* self, void* /*a1*/, void* /*a2*/, void* a3, void* a4)
{
    return (long long)self->Slot40(a3, a4);
}
