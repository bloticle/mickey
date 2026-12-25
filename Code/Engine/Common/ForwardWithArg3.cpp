// Tail-call Target(a, b, Arg3).

extern "C" {
extern char Arg3[];
void Target(void* a, void* b, void* arg3);

void ForwardWithArg3(void* a, void* b)
{
    Target(a, b, Arg3);
}
}
