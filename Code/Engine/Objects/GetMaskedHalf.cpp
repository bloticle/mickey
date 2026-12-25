// Return a masked/shifted 16-bit unsigned field from an object.
// Matches retail 12-byte functions emitting `lhz r0, OFF(r3); rlwinm r3, r0, SH, MB, ME; blr`.

extern "C" unsigned int GetMaskedHalf(const char* self)
{
    unsigned int val = *reinterpret_cast<const unsigned short*>(self + FIELD_OFFSET);
#if SHIFT_DIR == 0
    return val & BIT_MASK;
#elif SHIFT_DIR == 1
    return (val >> SHIFT_AMT) & BIT_MASK;
#else
    return (val << SHIFT_AMT) & BIT_MASK;
#endif
}
