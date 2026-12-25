// Store a constant 32-bit word into an object field and return a constant integer.
// Matches retail 16-byte functions emitting `li r0, V; stw r0, OFF(r3); li r3, R; blr`.

extern "C" int SetFieldAndReturn(char* object)
{
    *reinterpret_cast<int*>(object + FIELD_OFFSET) = FIELD_VALUE;
    return RET_VALUE;
}
