// Store third argument into *out.

extern "C" void StoreArg2ToOut(unsigned int* out, unsigned int /*a*/, unsigned int b)
{
    *out = b;
}
