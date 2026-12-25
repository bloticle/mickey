// Null-checked indirect field getter: `return self->ptr ? self->ptr->field : 0;`.
// Matches retail 28-byte DOL functions.

extern "C" unsigned int GetNestedWordOrNull(const char* self)
{
    const char* inner = *reinterpret_cast<const char* const*>(self + OFFSET_A);
    if (inner != 0)
        return *reinterpret_cast<const unsigned int*>(inner + OFFSET_B);
    return 0;
}
