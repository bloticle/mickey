// If a byte flag on self is nonzero, tail-call Target with the word at +0x4 of the second argument.

extern "C" {
void Target(void* ptr);

struct Self {
    unsigned char pad[FLAG_OFF];
    unsigned char flag;
};

struct Arg {
    unsigned int pad0;
    void* ptr;
};

void CallIfByteFlagArg1(Self* self, Arg* arg)
{
    if (self->flag != 0)
        Target(arg->ptr);
}
}
