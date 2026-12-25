// Return a 32-bit constant whose low 16 bits are zero (`lis r3, hi; blr`).
// Matches retail 8-byte constant getters.

extern "C" int ReturnConstHi()
{
    return CONST_VALUE;
}
