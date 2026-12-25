// Copy a 32-bit word from `src + SRC_OFFSET` to `dst + DST_OFFSET`.
// Matches retail 12-byte functions emitting `lwz r0, A(r4); stw r0, B(r3); blr`.

extern "C" void CopyWordField(char* dst, const char* src)
{
    *reinterpret_cast<unsigned int*>(dst + DST_OFFSET) =
        *reinterpret_cast<const unsigned int*>(src + SRC_OFFSET);
}
