// Store 0 into *out (arg1) and return 0.

extern "C" int ZeroOutAndReturn0(void* /*self*/, unsigned int* out)
{
    *out = 0;
    return 0;
}
