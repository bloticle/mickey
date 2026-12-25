// Tail-call forwarding (a, b) as (a, a, b).

extern "C" {
void Target(void* first, void* second, void* third);

void ForwardSwap01(void* a, void* b)
{
    Target(a, a, b);
}
}
