// Store a constant 32-bit immediate into an object field at FIELD_OFFSET.
// Matches retail 12-byte functions emitting `li r0, VAL; stw r0, OFF(r3); blr`.

extern "C" void SetFieldConstU32(char* object)
{
    *reinterpret_cast<int*>(object + FIELD_OFFSET) = CONST_VALUE;
}
