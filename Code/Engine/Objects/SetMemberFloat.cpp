// Store a float parameter into a field of a member object.
// Matches retail 12-byte functions emitting `lwz r3, A(r3); stfs f1, B(r3); blr`.

extern "C" void SetMemberFloat(char* self, float value)
{
    char* inner = *reinterpret_cast<char**>(self + OFFSET_A);
    *reinterpret_cast<float*>(inner + OFFSET_B) = value;
}
