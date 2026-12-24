// Insertion into an open hash table that keeps its collision chains by index.
// Entry links use -2 for an empty slot and -1 for the end of a chain. An entry
// that sits in another chain's slot is moved out before the new one is stored.
struct Entry {
    int next;
    unsigned hash;
#ifndef Payload
    char payload[ENTRY_SIZE - 8];
#endif

    bool IsEmpty() const { return next == -2; }
};
struct Table {
    int count;
    unsigned mask;
};
struct ProbedHashSet {
    Table* table;

    Entry& At(unsigned index) const { return reinterpret_cast<Entry*>(table + 1)[index]; }
};

extern "C" {
void CheckExpand(ProbedHashSet* set);
void ConstructPayload(void* payload, const void* key);
void CopyEntry(Entry* target, const Entry* source);
void AssignPayload(void* payload, const void* key);

void InsertHashed(ProbedHashSet* set, void*, const void* key, unsigned hash)
{
    CheckExpand(set);
    hash &= set->table->mask;
    ++set->table->count;
    Entry* natural = &set->At(hash);
    if (natural->IsEmpty()) {
        if (natural) {
            natural->next = -1;
            ConstructPayload(natural->payload, key);
        }
    } else {
        unsigned free = hash;
        do {
            free = (free + 1) & set->table->mask;
        } while (!set->At(free).IsEmpty());
        Entry* blank = &set->At(free);
        if (hash == natural->hash) {
            if (blank)
                CopyEntry(blank, natural);
            AssignPayload(natural->payload, key);
            natural->next = free;
        } else {
            unsigned index = natural->hash;
            for (;;) {
                Entry* entry = &set->At(index);
                if (entry->next == int(hash)) {
                    if (blank)
                        CopyEntry(blank, natural);
                    entry->next = free;
                    break;
                }
                index = entry->next;
            }
            AssignPayload(natural->payload, key);
            natural->next = -1;
        }
    }
    natural->hash = hash;
}
}
