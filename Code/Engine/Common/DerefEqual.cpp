// Compare two dereferenced uint32 pointers for equality.

extern "C" {
int DerefEqual(void* /*self*/, const unsigned int* a, const unsigned int* b)
{
    return *a == *b;
}
}
