// Forward (b, a + 0x10) to target.

extern "C" {
void ForwardTarget(void* a, void* b);

void SwapWithPlus10Forward(char* a, void* b)
{
    ForwardTarget(b, a + 0x10);
}
}
