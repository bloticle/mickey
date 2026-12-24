// Open-addressed table of the physics middleware with 32-bit keys and linear probing.
// The key -1 marks a free slot, and capacity is a power of two stored as a mask.
// The table type is known only through these functions, so the names are descriptive.
struct ProbeEntry {
    unsigned key;
    int value;
};

// Byte-sized truth value; the sign extension in retail shows that it wraps a char.
struct ByteBool {
    signed char value;

    ByteBool(bool state) : value(state) {}
    operator bool() const { return value != 0; }
};

inline unsigned HashKey(unsigned key) { return (key >> 4) * 0x9e3779b1; }

struct ProbeTable {
    ProbeEntry* entries;
    int count;
    int mask;

    int HomeSlot(unsigned key) const { return mask & HashKey(key); }

    int Find(unsigned key) const
    {
        if (mask > 0) {
            for (int slot = HomeSlot(key); entries[slot].key != 0xffffffff; slot = (slot + 1) & mask) {
                unsigned found = entries[slot].key;
                if (found == key)
                    return slot;
            }
        }
        return mask + 1;
    }
    ByteBool IsValid(int slot) const { return slot <= mask; }
};

enum Result { kSuccess, kFailure };

extern "C" {
void RemoveSlot(ProbeTable* self, int slot);

#ifdef FindProbeSlot
int FindProbeSlot(const ProbeTable* self, unsigned key)
{
    if (self->mask > 0) {
        for (int slot = self->HomeSlot(key); self->entries[slot].key != 0xffffffff; slot = (slot + 1) & self->mask) {
            unsigned found = self->entries[slot].key;
            if (found == key)
                return slot;
        }
    }
    return self->mask + 1;
}
#endif

#ifdef GetProbeValue
Result GetProbeValue(const ProbeTable* self, unsigned key, int* value)
{
    int slot = self->Find(key);
    if (self->IsValid(slot)) {
        *value = self->entries[slot].value;
        return kSuccess;
    }
    return kFailure;
}
#endif

#ifdef RemoveProbeKey
Result RemoveProbeKey(ProbeTable* self, unsigned key)
{
    int slot = self->Find(key);
    if (self->IsValid(slot)) {
        RemoveSlot(self, slot);
        return kSuccess;
    }
    return kFailure;
}
#endif

#ifdef GetProbeValueOr
int GetProbeValueOr(const ProbeTable* self, unsigned key, int fallback)
{
    if (self->mask > 0) {
        for (int slot = self->HomeSlot(key); self->entries[slot].key != 0xffffffff; slot = (slot + 1) & self->mask) {
            unsigned found = self->entries[slot].key;
            if (found == key)
                return self->entries[slot].value;
        }
    }
    return fallback;
}
#endif

}
