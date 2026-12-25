// Return inline array element self->arr[idx] starting at offset +8.

extern "C" {
struct InlineArr8 {
    unsigned int pad00[2];
    void* arr[1];
};

void* GetInlineArr8Entry(const InlineArr8* self, unsigned int idx)
{
    return self->arr[idx];
}
}
