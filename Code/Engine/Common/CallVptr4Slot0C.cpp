// Tail-call virtual slot +0x0C on object with vptr at offset +4.

struct Pad4V {
    unsigned int pad00;
};

struct Vptr4Slot0C : Pad4V {
    virtual void Slot08();
    virtual void Slot0C();
};

extern "C" void CallVptr4Slot0C(Vptr4Slot0C* self)
{
    self->Slot0C();
}
