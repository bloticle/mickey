// Return whether the 32-bit words pointed to by two pointers are not equal.

extern "C" {
bool DerefWordsNotEqual(const unsigned int* lhs, const unsigned int* rhs)
{
    return *lhs != *rhs;
}
}
