// Set self->b60 = 1 and tail-call virtual slot +0x394.

struct Obj394 {
    virtual void Slot(int);
    unsigned char pad04[0x5C];
    unsigned char b60;
};

struct Obj394Big {
    unsigned char pad04[0x5C];
    unsigned char b60;
    virtual void V0() {}
    // Fallback check: use a vtable-only base for r12 allocation.
};
