// Return whether the 32-bit words pointed to by two pointers are equal.

extern "C" {
bool DerefWordsEqual(const unsigned int* lhs, const unsigned int* rhs)
{
    return *lhs == *rhs;
}
}
