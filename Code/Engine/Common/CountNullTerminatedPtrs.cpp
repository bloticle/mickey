// Count entries in a null-terminated pointer array.

extern "C" int CountNullTerminatedPtrs(void* const* arr)
{
    int count = 0;
    while (*arr != 0) {
        count++;
        arr++;
    }
    return count;
}
