// Indirect tail-call through a global function pointer forwarding all arguments.

extern "C" {
typedef void (*TargetFn)(void* arg);

extern TargetFn FuncPtr;

void CallIndirect(void* arg)
{
    FuncPtr(arg);
}
}
