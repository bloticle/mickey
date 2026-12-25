// Call a helper function and return 1 if its result is zero, else 0.

extern "C" {
int Target(void* arg);

int CallIsZero(void* arg)
{
    return Target(arg) == 0;
}
}
