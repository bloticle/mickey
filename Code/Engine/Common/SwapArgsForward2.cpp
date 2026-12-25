// Swap two pointer arguments (a, b) -> (b, a) and forward.

extern "C" {
void ForwardTarget(void* a, void* b);

void SwapArgsForward2(void* a, void* b)
{
    ForwardTarget(b, a);
}
}
