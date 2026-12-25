// Invoke global function pointer if non-null.

extern "C" {
extern void (*GlobalFn)();

void CallGlobalFnIfNonNull()
{
    if (GlobalFn != 0) {
        GlobalFn();
    }
}
}
