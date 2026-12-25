// Tail-call Target(a, b, 0, 0, Callback, Buf + 0x1000).

extern "C" {
extern char Buf[];
void Callback();
void Target(void* a, void* b, int zero1, int zero2, void (*cb)(), void* endPtr);

void ForwardWithBufEnd(void* a, void* b)
{
    Target(a, b, 0, 0, Callback, Buf + 0x1000);
}
}
