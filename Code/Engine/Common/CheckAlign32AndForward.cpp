// If arg is 0 or not 32-byte aligned, return -101; else forward (a, arg).

extern "C" {
int ForwardTarget(void* a, unsigned int arg);

int CheckAlign32AndForward(void* a, unsigned int arg)
{
    if (arg == 0 || (arg & 0x1Fu) != 0) {
        return -0x65;
    }
    return ForwardTarget(a, arg);
}
}
