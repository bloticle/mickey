// Round `2 * count` up to a power of two (minimum 8) and tail-call Target.

extern "C" {
void Target(void* a, void* b, int capacity);

void ReservePow2Min8(void* a, void* b, int count)
{
    int target = count * 2;
    int cap = 8;
    while (cap < target) {
        cap *= 2;
    }
    Target(a, b, cap);
}
}
