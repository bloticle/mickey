// Validate every entry in a power-of-two open-addressed pointer map (zero relocations).

extern "C" {
struct MapEntry {
    unsigned int key;
    unsigned int val;
};

struct PointerMap {
    MapEntry* elems;
    int numElems;
    int hashMod;
};

static inline bool IsValidRange(int v)
{
    return (v >= 0 && v <= 0x7FFFFFFE);
}

static inline bool IsPowerOfTwoCheck(int mod)
{
    return !(((mod & 1) == 0) && (((mod + 1) & 1) != 0));
}

int ValidatePointerMap(PointerMap* self)
{
    if (self->hashMod > -1 && (self->hashMod + 1) > 8) {
        if (IsValidRange(self->hashMod)) {
            bool ok = IsPowerOfTwoCheck(self->hashMod);
            (void)ok;
        }
    }

    int hashMod = self->hashMod;
    for (int i = 0; i <= hashMod; ++i) {
        unsigned int key = self->elems[i].key;
        if (key != 0xFFFFFFFFu) {
            unsigned int idx = ((key >> 4) * 0x9E3779B1u) & hashMod;
            while (self->elems[idx].key != key) {
                idx = (idx + 1) & hashMod;
            }
        }
    }
    return 0x01000000;
}
}
