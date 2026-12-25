// Load self->p44->p9D0; if non-null forward to Target, else return 0.

extern "C" {
struct Inner9D0 {
    unsigned char pad00[0x9D0];
    void* p9D0;
};

struct Outer44 {
    unsigned char pad00[0x44];
    Inner9D0* p44;
};

void* ForwardTarget(void* p);

void* CallNested9D0IfNonNull(Outer44* self)
{
    void* p = self->p44->p9D0;
    if (p != 0) {
        return ForwardTarget(p);
    }
    return 0;
}
}
