// Insert into a power-of-two hash table whose collision chains live inside the table.
// A next index of -2 marks an empty slot and -1 ends a chain.
struct HashEntry {
    int next;
    unsigned index;
    int value;
};

struct HashStorage {
    unsigned count;
    unsigned mask;
    HashEntry entries[1];
};

struct HashSet {
    HashStorage* storage;
};

extern "C" {
void GrowIfNeeded(HashSet* set, void* heap);
void CopyEntry(HashEntry* target, const HashEntry* source);
}

inline void* operator new(unsigned long, void* storage) { return storage; }

struct NewEntry : HashEntry {
    NewEntry(int item, int link)
    {
        next = link;
        value = item;
    }
    NewEntry(const HashEntry& source) { CopyEntry(this, &source); }
};

inline HashEntry& EntryAt(HashSet* set, unsigned index) { return set->storage->entries[index]; }

extern "C" void InsertValue(HashSet* set, void* heap, const int* value, unsigned hash)
{
    GrowIfNeeded(set, heap);
    hash &= set->storage->mask;
    set->storage->count++;
    HashEntry* natural = &EntryAt(set, hash);
    if (natural->next == -2) {
        new (natural) NewEntry(*value, -1);
    } else {
        unsigned blank = hash;
        do {
            blank = (blank + 1) & set->storage->mask;
        } while (EntryAt(set, blank).next != -2);
        HashEntry* free = &EntryAt(set, blank);
        if (hash == natural->index) {
            new (free) NewEntry(*natural);
            natural->value = *value;
            natural->next = blank;
        } else {
            int link = natural->index;
            for (;;) {
                HashEntry* entry = &EntryAt(set, link);
                if (entry->next == (int)hash) {
                    new (free) NewEntry(*natural);
                    entry->next = blank;
                    break;
                }
                link = entry->next;
            }
            natural->value = *value;
            natural->next = -1;
        }
    }
    natural->index = hash;
}
