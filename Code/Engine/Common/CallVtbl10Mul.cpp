// Tail-call virtual slot +0x10 with (a, b * c).

struct Vtbl10Obj {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot10(void* a, unsigned int prod);
};

extern "C" void CallVtbl10Mul(Vtbl10Obj* self, void* a, unsigned int b, unsigned int c)
{
    self->Slot10(a, b * c);
}
