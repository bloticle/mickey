// Insert 0 as argument 3 and forward 6 arguments to target.

extern "C" {
void ForwardTarget(void* a, void* b, void* c, void* d, void* e, void* f);

void ForwardInsertZeroArg3(void* a, void* b, void* c, void* d, void* e)
{
    ForwardTarget(a, b, c, 0, d, e);
}
}
