// Drop first parameter and forward 5 arguments to target.

extern "C" {
void ForwardTarget(void* a, void* b, void* c, void* d, void* e);

void SkipArg0Forward5(void* /*skip*/, void* a, void* b, void* c, void* d, void* e)
{
    ForwardTarget(a, b, c, d, e);
}
}
