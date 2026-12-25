// If ptr is non-null, call Register(ptr, fnA, fnB, 0).

extern "C" {
void FnA();
void FnB();
void RegisterTarget(void* ptr, void (*a)(), void (*b)(), void* c);

void RegisterIfNonNull2Fn(void* /*self*/, void* ptr)
{
    if (ptr != 0) {
        RegisterTarget(ptr, FnA, FnB, 0);
    }
}
}
