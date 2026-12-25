// Return 1 if *p == 0, else 0.

extern "C" int IsDerefZero(const unsigned int* p)
{
    return *p == 0;
}
