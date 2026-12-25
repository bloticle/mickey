// Store a constant 32-bit value into two fields of an object.
// Matches retail 16-byte functions emitting `li r0, V; stw r0, A(r3); stw r0, B(r3); blr`.

extern "C" void SetTwoFieldsConstU32(char* object)
{
    *reinterpret_cast<int*>(object + OFFSET_A) = CONST_VALUE;
    *reinterpret_cast<int*>(object + OFFSET_B) = CONST_VALUE;
}
