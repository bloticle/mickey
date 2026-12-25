// Return 3 if arg is 0, else 0.

extern "C" unsigned int Select3IfZero(void* /*self*/, unsigned int arg)
{
    return (arg == 0) ? 3u : 0u;
}
