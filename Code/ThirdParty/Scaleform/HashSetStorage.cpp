// Open hash set used by the Scaleform region: insertion with chained slots, and lookup by key.
// A slot whose next index is -2 is empty and -1 ends a chain. Key and value types are unknown.
extern "C" {
struct Table {
    unsigned int entryCount;
    unsigned int sizeMask;
};

#ifdef INSERT_ENTRY
struct Entry {
    int next;
    unsigned int hash;
    int value[7];
};

struct HashSet {
    Table* table;
};

void ExpandIfNeeded(HashSet* set);
void ConstructEntry(Entry* entry, const void* value, int next);
void CopyEntry(Entry* entry, const Entry* source);
void AssignValue(int* target, const void* source);

static inline Entry& GetEntry(HashSet* set, unsigned int index) { return ((Entry*)(set->table + 1))[index]; }

void InsertEntry(HashSet* self, void*, const void* value, unsigned int hash)
{
    ExpandIfNeeded(self);
    hash &= self->table->sizeMask;
    self->table->entryCount++;
    unsigned int index = hash;
    Entry* natural = &GetEntry(self, index);
    if (natural->next == -2) {
        if (natural)
            ConstructEntry(natural, value, -1);
    } else {
        unsigned int blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->table->sizeMask;
        } while (GetEntry(self, blankIndex).next != -2);
        Entry* blank = &GetEntry(self, blankIndex);
        if (index == natural->hash) {
            if (blank)
                CopyEntry(blank, natural);
            AssignValue(natural->value, value);
            natural->next = blankIndex;
        } else {
            unsigned int collided = natural->hash;
            for (;;) {
                Entry* entry = &GetEntry(self, collided);
                if (entry->next == (int)index) {
                    if (blank)
                        CopyEntry(blank, natural);
                    entry->next = blankIndex;
                    break;
                }
                collided = entry->next;
            }
            AssignValue(natural->value, value);
            natural->next = -1;
        }
    }
    natural->hash = hash;
}
#endif

#ifdef FIND_ENTRY
struct Entry {
    int next;
    unsigned int hash;
    int value[2];
};

struct HashSet {
    Table* table;
};

int IsEqual(const int* value, const void* key);

static inline Entry* GetEntry(const HashSet* set, unsigned int index) { return (Entry*)(set->table + 1) + index; }

int FindEntry(const HashSet* self, const void* key, unsigned int hash)
{
    unsigned int index = hash;
    const Entry* entry = GetEntry(self, index);
    if (entry->next == -2 || index != entry->hash)
        return -1;
    for (;;) {
        if (hash == entry->hash && IsEqual(entry->value, key))
            return index;
        index = entry->next;
        if (index == 0xFFFFFFFF)
            break;
        entry = GetEntry(self, index);
    }
    return -1;
}
#endif

}
