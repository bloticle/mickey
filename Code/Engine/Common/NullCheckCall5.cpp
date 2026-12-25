// Null-checked call forwarding (obj, arg, 0, arg2, arg3).

extern "C" {
int Target(void* obj, void* arg, int zero, void* arg2, void* arg3);

int NullCheckCall5(void* obj, void* arg, void* arg2, void* arg3)
{
    if (obj != 0)
        return Target(obj, arg, 0, arg2, arg3);
    return 0;
}
}
