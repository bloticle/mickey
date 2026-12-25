// Forward to target if signed byte at +0x78 is non-zero.

extern "C" {
struct Flag78Obj {
    unsigned char pad00[0x78];
    signed char flag78;
};

void ForwardTarget(Flag78Obj* self);

void CallIfS8Field78(Flag78Obj* self)
{
    if (self->flag78 != 0) {
        ForwardTarget(self);
    }
}
}
