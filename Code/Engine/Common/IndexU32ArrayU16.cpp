// Index into a 4-byte-element array pointer at offset 0 using an unsigned short index.

extern "C" {
struct U32Array {
    unsigned int* data;
};

unsigned int* IndexU32ArrayU16(U32Array* self, unsigned short index)
{
    return &self->data[index];
}
}
