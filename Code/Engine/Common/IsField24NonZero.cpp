// Return 1 if self->w24 != 0, else 0.

extern "C" {
struct Obj24 {
    unsigned char pad00[0x24];
    unsigned int w24;
};

int IsField24NonZero(const Obj24* self)
{
    return self->w24 != 0;
}
}
