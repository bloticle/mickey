// Add an entry to an open-addressed hash set whose collisions are chained
// through entry indices. Entries follow an eight-byte header. An empty slot has
// the link -2 and the end of a chain has -1. Key types are unknown.
struct Entry {
    int next;
#ifdef STORED_HASH
    unsigned hash;
    int key;
    unsigned NaturalSlot(unsigned) const { return hash; }
#else
    unsigned key;
    int value;
    unsigned NaturalSlot(unsigned mask) const { return mask & key; }
#endif
    bool IsEmpty() const { return next == -2; }
};

struct EntryTable {
    int count;
    unsigned mask;
    Entry entries[1];
};

struct HashSet {
    EntryTable* table;
};

extern "C" {
void ExpandIfNeeded(HashSet* set, void* allocator);
void ConstructEntry(Entry* entry, const void* key, int next);
void CopyEntry(Entry* target, const Entry* source);
void AssignKey(void* target, const void* key);
}

inline void PlaceEntry(Entry* target, const void* key, int next)
{
    if (target)
        ConstructEntry(target, key, next);
}
inline void PlaceEntry(Entry* target, const Entry* source)
{
    if (target)
        CopyEntry(target, source);
}

extern "C" void AddEntry(HashSet* set, void* allocator, const void* key, unsigned hash)
{
    ExpandIfNeeded(set, allocator);
#ifdef STORED_HASH
    hash &= set->table->mask;
    unsigned index = hash;
#else
    unsigned index = hash & set->table->mask;
#endif
    set->table->count++;
    Entry* natural = &set->table->entries[index];
    if (natural->IsEmpty()) {
        PlaceEntry(natural, key, -1);
    } else {
        unsigned blank = index;
        do {
            blank = (blank + 1) & set->table->mask;
        } while (!set->table->entries[blank].IsEmpty());
        Entry* free = &set->table->entries[blank];
        if (natural->NaturalSlot(set->table->mask) == index) {
            PlaceEntry(free, natural);
            AssignKey(&natural->key, key);
            natural->next = blank;
        } else {
#ifdef STORED_HASH
            EntryTable* table = set->table;
#else
            EntryTable* table = *(EntryTable* const*)set; // Read again, not reused.
#endif
            unsigned slot = natural->NaturalSlot(table->mask);
            for (;;) {
                Entry* previous = &table->entries[slot];
                if (previous->next == (int)index) {
                    PlaceEntry(free, natural);
                    previous->next = blank;
                    break;
                }
                slot = previous->next;
            }
            AssignKey(&natural->key, key);
            natural->next = -1;
        }
    }
#ifdef STORED_HASH
    natural->hash = index;
#endif
}
