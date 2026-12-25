// Call virtual slot +0x1C on src, store (src->w14, result) into out.

struct SrcVtbl1C {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual unsigned int Slot1C();
    unsigned char pad04[0x10];
    unsigned int w14;
};

struct PairOut {
    unsigned int w0;
    unsigned int w4;
};

extern "C" void QueryPairFromVtbl1C(PairOut* out, SrcVtbl1C* src)
{
    unsigned int res = src->Slot1C();
    out->w0 = src->w14;
    out->w4 = res;
}
