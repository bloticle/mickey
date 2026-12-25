// Indirect tail-call through a global function pointer forwarding the second argument.

extern "C" {
typedef void (*TargetFn)(void* arg);

extern TargetFn FuncPtr;

void CallIndirectArg1(void* unused, void* arg)
{
    (void)unused;
    TargetFn fn = FuncPtr;
    fn(arg);
}
}
