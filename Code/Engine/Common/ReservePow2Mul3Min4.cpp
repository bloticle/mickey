// Round `3 * count` up to a power of two (minimum 4) and tail-call Target.

extern "C" {
void Target(void* a, int capacity);

void ReservePow2Mul3Min4(void* a, int count)
{
    int target = count * 3;
    int cap = 4;
    while (cap < target) {
        cap *= 2;
    }
    Target(a, cap);
}
}
