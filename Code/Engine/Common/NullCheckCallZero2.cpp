// Null-checked call forwarding (obj, a, b, 0, 0).

extern "C" {
int Target(void* obj, void* a, void* b, int zero1, int zero2);

int NullCheckCallZero2(void* obj, void* a, void* b)
{
    if (obj != 0)
        return Target(obj, a, b, 0, 0);
    return 0;
}
}
