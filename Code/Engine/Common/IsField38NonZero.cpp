// Return 1 if self->w38 != 0, else 0.

extern "C" {
struct Obj38W {
    unsigned char pad00[0x38];
    unsigned int w38;
};

int IsField38NonZero(const Obj38W* self)
{
    return self->w38 != 0;
}
}
