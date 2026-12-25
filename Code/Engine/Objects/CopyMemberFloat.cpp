// Copy a float from a member object into an output buffer.
// Matches retail 16-byte functions emitting `lwz r3, A(r3); lfs f0, B(r3); stfs f0, C(r4); blr`.

extern "C" void CopyMemberFloat(const char* self, char* out)
{
    const char* inner = *reinterpret_cast<const char* const*>(self + OFFSET_A);
    *reinterpret_cast<float*>(out + OFFSET_C) = *reinterpret_cast<const float*>(inner + OFFSET_B);
}
