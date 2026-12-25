// Reset tagged value slot at +0x30 (freeing if flag 0x40 set) and assign unsigned int as double.

extern "C" {
struct TaggedVal30 {
    unsigned char pad00[0x30];
    void* p30;
    unsigned int type34;
    double d38;
};

void FreeVal(void* ptr, void** slot, double sizeVal);

void SetTaggedValU32AsDouble(TaggedVal30* self, unsigned int val)
{
    if (self->type34 & 0x40u) {
        FreeVal(self->p30, &self->p30, self->d38);
        self->p30 = 0;
    }
    self->type34 = 3;
    self->d38 = static_cast<double>(val);
}
}
