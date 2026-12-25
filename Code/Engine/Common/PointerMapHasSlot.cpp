// Return whether idx <= self->hashMod as a Havok hkBool (bit 24 set when true).

extern "C" {
struct PointerMap {
    void* elems;
    int numElems;
    int hashMod;
};

unsigned int PointerMapHasSlot(const PointerMap* self, int idx)
{
    return static_cast<unsigned int>(idx <= self->hashMod) << 24;
}
}
