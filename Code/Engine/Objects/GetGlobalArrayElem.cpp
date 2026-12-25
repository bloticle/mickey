// Return the address of an element inside a global array.
// Matches retail 20-byte REL functions emitting `lis r3, s@ha; slwi r0, r4, SH; addi r3, r3, s@l; add r3, r3, r0; blr`.

extern "C" {
extern char globalArray[];

void* GetGlobalArrayElem(unsigned int index)
{
    return globalArray + (index << ELEM_SHIFT);
}
}
