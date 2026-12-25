// Chained pointer dereference getter returning `((self->fieldA)->fieldB)`.
// Matches retail 12-byte functions emitting `lwz r3, A(r3); lwz r3, B(r3); blr`.

extern "C" unsigned int GetChainedWord(const char* self)
{
    const char* inner = *reinterpret_cast<const char* const*>(self + OFFSET_A);
    return *reinterpret_cast<const unsigned int*>(inner + OFFSET_B);
}
