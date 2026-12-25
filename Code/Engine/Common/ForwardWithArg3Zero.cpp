// Forward (a, b, c, 0) to target.

extern "C" {
void ForwardTarget(void* a, void* b, void* c, void* d);

void ForwardWithArg3Zero(void* a, void* b, void* c)
{
    ForwardTarget(a, b, c, 0);
}
}
