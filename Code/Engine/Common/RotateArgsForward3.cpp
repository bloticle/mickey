// Rotate three pointer arguments (a, b, c) -> (b, c, a) and forward.

extern "C" {
void ForwardTarget(void* a, void* b, void* c);

void RotateArgsForward3(void* a, void* b, void* c)
{
    ForwardTarget(b, c, a);
}
}
