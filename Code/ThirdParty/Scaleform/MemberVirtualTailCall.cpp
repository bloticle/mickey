// Scaleform null-checked member virtual tail-call forwarder (DOL, 32 B, -O4,s).
struct Target {
    virtual void Pad00() = 0; virtual void Pad04() = 0; virtual void Pad08() = 0; virtual void Pad0C() = 0;
    virtual void Pad10() = 0; virtual void Pad14() = 0; virtual void Pad18() = 0; virtual void Pad1C() = 0;
    virtual void Pad20() = 0; virtual void Pad24() = 0; virtual void Pad28() = 0; virtual void Pad2C() = 0;
    virtual void Pad30() = 0; virtual void Pad34() = 0; virtual void Pad38() = 0; virtual void Pad3C() = 0;
    virtual void Pad40() = 0; virtual void Pad44() = 0; virtual void Pad48() = 0; virtual void Pad4C() = 0;
    virtual void Pad50() = 0; virtual void Pad54() = 0; virtual void Pad58() = 0; virtual void Pad5C() = 0;
    virtual void Pad60() = 0; virtual void Pad64() = 0; virtual void Pad68() = 0; virtual void Pad6C() = 0;
    virtual void Pad70() = 0; virtual void Pad74() = 0; virtual void Pad78() = 0; virtual void Pad7C() = 0;
};

struct Host {
    char pad[MEMBER_OFF];
    Target* target;
};

extern "C" void Entry(Host* self) {
    if (self->target) {
        self->target->VFN();
    }
}
