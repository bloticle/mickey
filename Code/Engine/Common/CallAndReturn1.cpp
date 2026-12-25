// Call a helper function and return 1.

extern "C" {
void Target(void* arg);

int CallAndReturn1(void* arg)
{
    Target(arg);
    return 1;
}
}
