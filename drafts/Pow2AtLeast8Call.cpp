// Round double the count up to a power of two at least 8 and tail-call Target.

extern "C" {
void Target(void* a, void* b, int capacity);

void Pow2AtLeast8Call(void* a, void* b, int count)
{
    int doubled = count * 2;
    int cap = 8;
    while (cap < doubled)
        cap <<= 1;
    Target(a, b, cap);
}
}
