// Tail-call shifting four arguments left by dropping the first argument.

extern "C" {
void Target(void* a, void* b, void* c, void* d);

void ForwardShiftArgs4(void* unused, void* a, void* b, void* c, void* d)
{
    (void)unused;
    Target(a, b, c, d);
}
}
