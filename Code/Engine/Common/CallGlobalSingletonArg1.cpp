// Forward (GlobalSingleton, arg) to target.

extern "C" {
extern void* GlobalSingleton;
void ForwardTarget(void* singleton, void* arg);

void CallGlobalSingletonArg1(void* arg)
{
    ForwardTarget(GlobalSingleton, arg);
}
}
