// Free holder->p4 if self->flag10 is non-zero.

extern "C" {
struct FlagObj {
    unsigned char pad00[0x10];
    unsigned char flag10;
};

struct PtrHolder {
    unsigned int w0;
    void* p4;
};

void FreeMem(void* ptr);

void FreeHolderIfFlag10(FlagObj* self, PtrHolder* holder)
{
    if (self->flag10 != 0) {
        FreeMem(holder->p4);
    }
}
}
