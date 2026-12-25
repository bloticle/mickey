// Copy a 32-bit word from the third argument into the second argument.
// Matches retail 12-byte functions emitting `lwz r0, A(r5); stw r0, B(r4); blr`.

extern "C" void CopyWordArg2ToArg1(void*, char* dst, const char* src)
{
    *reinterpret_cast<unsigned int*>(dst + DST_OFFSET) =
        *reinterpret_cast<const unsigned int*>(src + SRC_OFFSET);
}
