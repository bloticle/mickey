// If byte flag at self+0x10 is non-zero, tail-call Free(arg->ptr4).

extern "C" {
struct FlagOwner {
    unsigned char pad00[0x10];
    unsigned char flag;
};

struct PtrHolder {
    unsigned int pad00;
    void* ptr;
};

void FreeFn(void* ptr);

void FreeIfFlag10(FlagOwner* self, PtrHolder* holder)
{
    if (self->flag != 0)
        FreeFn(holder->ptr);
}
}
