// Release any existing owned value on a variant (when type bit 0x40 is set) and store an
// unsigned integer converted to double with type tag 3.

extern "C" {
void FreeValue(void* data, void** dataPtr, double num);

struct Variant {
    unsigned char pad00[0x30];
    void* data;
    unsigned int type;
    double number;
};

void ResetVariantToUint(Variant* self, unsigned int value)
{
    if ((self->type & 0x40u) != 0) {
        FreeValue(self->data, &self->data, self->number);
        self->data = 0;
    }
    self->type = 3;
    self->number = static_cast<double>(value);
}
}
