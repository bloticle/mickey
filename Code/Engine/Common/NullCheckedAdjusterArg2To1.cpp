// Adjust a non-null first argument by a constant byte offset and forward the third argument.

extern "C" {
void Target(void* adjusted, void* arg);

void NullCheckedAdjusterArg2To1(char* base, void* unused, void* arg)
{
    (void)unused;
    if (base)
        base -= OFFSET;
    Target(base, arg);
}
}
