// Drop second parameter and forward (a, c) to target.

extern "C" {
void ForwardTarget(void* a, void* b);

void SkipArg1Forward2(void* a, void* /*skip*/, void* b)
{
    ForwardTarget(a, b);
}
}
