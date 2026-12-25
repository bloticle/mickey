// Initialize an 8-byte pair from a pointer and a dereferenced uint32 pointer.

extern "C" {
struct OutPair {
    void* first;
    unsigned int second;
};

OutPair* MakeOutPair(OutPair* out, void* first, const unsigned int* secondPtr)
{
    unsigned int second = *secondPtr;
    out->first = first;
    out->second = second;
    return out;
}
}
