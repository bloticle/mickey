// Drop first parameter and forward (b, c) to target.

extern "C" {
void ForwardTarget(void* a, void* b);

void SkipArg0Forward2(void* /*skip*/, void* a, void* b)
{
    ForwardTarget(a, b);
}
}
