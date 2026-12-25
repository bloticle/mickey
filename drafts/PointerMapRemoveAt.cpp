// Remove an entry at `index` from a power-of-two open-addressed pointer map
// using Knuth multiplicative hashing (0x9E3779B1) and backward-shift compaction.

extern "C" {
struct MapEntry {
    unsigned int key;
    unsigned int val;
};

struct PointerMap {
    MapEntry* elems;
    int numElems;
    unsigned int hashMod;
};

static inline unsigned int HashKey(unsigned int key)
{
    return (key >> 4) * 0x9E3779B1u;
}

void PointerMapRemoveAt(PointerMap* self, unsigned int index)
{
    self->numElems--;
    self->elems[index].key = 0xFFFFFFFFu;

    int end = (index + self->hashMod) & self->hashMod;
    while (self->elems[end].key != 0xFFFFFFFFu) {
        end = (end + self->hashMod) & self->hashMod;
    }

    int start = (end + 1) & self->hashMod;
    int cur = (index + 1) & self->hashMod;
    while (self->elems[cur].key != 0xFFFFFFFFu) {
        unsigned int hash = HashKey(self->elems[cur].key) & self->hashMod;
        if (!((cur >= start && hash > index) ||
              (cur < index && (hash > index || hash <= cur)) ||
              (hash > index && hash < start))) {
            self->elems[index].key = self->elems[cur].key;
            self->elems[index].val = self->elems[cur].val;
            self->elems[cur].key = 0xFFFFFFFFu;
            index = cur;
        }
        cur = (cur + 1) & self->hashMod;
    }
}
}
