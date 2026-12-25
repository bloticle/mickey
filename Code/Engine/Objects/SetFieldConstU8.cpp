// Store a constant 8-bit immediate into an object field at FIELD_OFFSET.
// Matches retail 12-byte functions emitting `li r0, VAL; stb r0, OFF(r3); blr`.

extern "C" void SetFieldConstU8(char* object)
{
    *reinterpret_cast<unsigned char*>(object + FIELD_OFFSET) = CONST_VALUE;
}
