// Map 0 -> 1, 1 -> 0, else 6.

extern "C" int Map01Else6(void* /*self*/, unsigned int val)
{
    if (val == 0) {
        return 1;
    }
    return (val == 1) ? 0 : 6;
}
