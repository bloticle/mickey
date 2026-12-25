// Register a non-null second argument with two callbacks and a null user pointer.

extern "C" {
void Register(void* obj, void* fn1, void* fn2, void* ctx);
extern char Fn1[];
extern char Fn2[];

void RegisterExitIfNonNull(void* unused, void* obj)
{
    (void)unused;
    if (obj != 0)
        Register(obj, Fn1, Fn2, 0);
}
}
