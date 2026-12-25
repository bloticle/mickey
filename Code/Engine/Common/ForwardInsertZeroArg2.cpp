// Forward (a, b, 0, c) to target.

extern "C" {
void ForwardTarget(void* a, void* b, void* c, void* d);

void ForwardInsertZeroArg2(void* a, void* b, void* c)
{
    ForwardTarget(a, b, 0, c);
}
}
