// Shift array elements left by one when count > 1.

extern "C" void* memcpy(void* dst, const void* src, unsigned int size);

extern "C" void ShiftLeftU32Array(void* /*a*/, void* /*b*/, unsigned int count, unsigned int* arr)
{
    if (count == 1)
        return;
    unsigned int bytes = count * 4;
    unsigned int copyBytes = bytes - 4;
    if (bytes >= copyBytes) {
        memcpy(arr, arr + 1, copyBytes);
    }
}
