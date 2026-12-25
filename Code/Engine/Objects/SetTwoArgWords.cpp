// Store two 32-bit argument values into an object passed as the second parameter.
// Matches retail 12-byte functions emitting `stw r5, A(r4); stw r6, B(r4); blr`.

extern "C" void SetTwoArgWords(void*, char* dst, unsigned int a, unsigned int b)
{
    *reinterpret_cast<unsigned int*>(dst + OFFSET_A) = a;
    *reinterpret_cast<unsigned int*>(dst + OFFSET_B) = b;
}
