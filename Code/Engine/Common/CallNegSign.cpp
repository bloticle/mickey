// Return 1 if the called helper returns a negative signed integer, else 0.

extern "C" {
int Target(void* arg);

unsigned int CallNegSign(void* arg)
{
    return static_cast<unsigned int>(Target(arg)) >> 31;
}
}
