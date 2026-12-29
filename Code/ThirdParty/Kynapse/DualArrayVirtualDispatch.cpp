// Kynapse dual-array virtual call loop (REL, 168 B, -schedule off).
struct Elem {
    virtual void Pad00() = 0; // +0x08
    virtual void Pad04() = 0; // +0x0C
    virtual void Pad08() = 0; // +0x10
    virtual void VFn14() = 0; // +0x14
    virtual void VFn18() = 0; // +0x18
    virtual void VFn1C() = 0; // +0x1C
    virtual void VFn20() = 0; // +0x20
    virtual void VFn24() = 0; // +0x24
    virtual void VFn28() = 0; // +0x28
    virtual void VFn2C() = 0; // +0x2C
    virtual void VFn30() = 0; // +0x30
};

struct DualList {
    int pad0;
    Elem** arr0;
    int count0;
    Elem** arr1;
    int count1;
};

extern "C" void Entry(DualList* self) {
    for (int i = 0; i < self->count1; ++i) {
        self->arr1[i]->VFN1();
    }
    for (int i = 0; i < self->count0; ++i) {
        self->arr0[i]->VFN2();
    }
}
