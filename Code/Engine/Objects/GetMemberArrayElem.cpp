// Return the address of an element inside a pointer-array member.
// Matches retail 16-byte functions emitting `lwz r3, OFF(r3); slwi r0, r4, SH; add r3, r3, r0; blr`.

extern "C" void* GetMemberArrayElem(char* self, unsigned int index)
{
    char* base = *reinterpret_cast<char**>(self + FIELD_OFFSET);
    return base + (index << ELEM_SHIFT);
}
