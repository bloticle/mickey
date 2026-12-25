// Atomically swap GlobalPtr (SDA21) with val and return old value.

extern "C" {
extern void* GlobalPtr;

void* SwapGlobalPtrSDA(void* val)
{
    void* old = GlobalPtr;
    GlobalPtr = val;
    return old;
}
}
