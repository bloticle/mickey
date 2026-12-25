// Store a constant 32-bit value into three fields of an object.
// Matches retail 20-byte functions emitting `li r0, V; stw r0, A(r3); stw r0, B(r3); stw r0, C(r3); blr`.

extern "C" void SetThreeFieldsConstU32(char* object)
{
    *reinterpret_cast<int*>(object + OFFSET_A) = CONST_VALUE;
    *reinterpret_cast<int*>(object + OFFSET_B) = CONST_VALUE;
    *reinterpret_cast<int*>(object + OFFSET_C) = CONST_VALUE;
}
