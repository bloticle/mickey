// Destroy all elements of a uint16-counted array with stride STRIDE and zero its count.

extern "C" {
struct AllocTag {
    unsigned char empty;
};

void DestroyElem(const AllocTag& tag, void* elem);

struct U16Array {
    char* data;
    unsigned short count;
};

void ClearU16Array(U16Array* self)
{
    AllocTag tag;
    const AllocTag* tagPtr = &tag;
    unsigned short count = self->count;
    int i;
    char* cur = self->data;
    tag.empty = 0;
    for (i = 0; i < count; ++i) {
        DestroyElem(*tagPtr, cur);
        cur += STRIDE;
    }
    self->count = 0;
}
}
