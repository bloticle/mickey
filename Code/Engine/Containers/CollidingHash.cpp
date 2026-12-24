// Hash table that keeps collision chains inside one array of twelve-byte entries.
// A link of -2 marks an empty entry and -1 ends a chain. Key classes are not identified yet.
struct HashEntry {
    int next;
    int index;
    void* value;
};

struct HashData {
    int count;
    unsigned mask;
    HashEntry entries[1];
};

struct HashTable {
    HashData* data;
};

extern "C" {
void CopyKey(void** result, const void* source);
void DestroyKey(void** key, int mode);
void AssignKey(void** key, const void* source);
void FreeMemory(void* memory);
}

#ifdef CLEAR_TABLE
extern "C" void ClearTable(HashTable* table)
{
    if (table->data) {
        unsigned i;
        unsigned mask = table->data->mask;
        for (i = 0; i <= mask; i++) {
            HashEntry* entry = &table->data->entries[i];
            if (entry->next != -2) {
                if (&entry->value)
                    DestroyKey(&entry->value, -1);
                entry->next = -2;
            }
        }
        FreeMemory(table->data);
        table->data = 0;
    }
}
#endif

#ifdef ADD_ENTRY
extern "C" {
void ReserveEntry(HashTable* table, void* allocator);
void ConstructEntry(HashEntry* entry, void** value, int next);
void CopyEntry(HashEntry* entry, const HashEntry* source);

void AddEntry(HashTable* table, void* allocator, void* const* key, unsigned hash)
{
    ReserveEntry(table, allocator);
    hash &= table->data->mask;
    table->data->count++;
    HashEntry* natural = &table->data->entries[hash];
    if (natural->next == -2) {
        void* value;
        bool constructed = false;
        if (natural) {
            CopyKey(&value, *key);
            constructed = true;
            ConstructEntry(natural, &value, -1);
        }
        if (constructed)
            DestroyKey(&value, -1);
    } else {
        unsigned blank = hash;
        do {
            blank = (blank + 1) & table->data->mask;
        } while (table->data->entries[blank].next != -2);
        HashEntry* blankEntry = &table->data->entries[blank];
        if (hash == natural->index) {
            if (blankEntry)
                CopyEntry(blankEntry, natural);
            void* value;
            CopyKey(&value, *key);
            AssignKey(&natural->value, value);
            DestroyKey(&value, -1);
            natural->next = blank;
        } else {
            int collided = natural->index;
            for (;;) {
                HashEntry* entry = &table->data->entries[collided];
                if (entry->next == (int)hash) {
                    if (blankEntry)
                        CopyEntry(blankEntry, natural);
                    entry->next = blank;
                    break;
                }
                collided = entry->next;
            }
            void* value;
            CopyKey(&value, *key);
            AssignKey(&natural->value, value);
            DestroyKey(&value, -1);
            natural->next = -1;
        }
    }
    natural->index = hash;
}
}
#endif

#ifdef SET_ENTRY
struct KeyHash {
    int state;
};

extern "C" {
unsigned HashKey(const KeyHash* hash, void* key);
int FindIndex(HashTable* table, void* const* key, unsigned index);
void AddEntry(HashTable* table, void* allocator, void* const* key, unsigned hash);

void SetEntry(HashTable* table, void* allocator, void* const* key)
{
    void* hashed;
    void* value;
    CopyKey(&hashed, *key);
    KeyHash hasher;
    unsigned hash = HashKey(&hasher, hashed);
    DestroyKey(&hashed, -1);
    int index = -1;
    if (table->data)
        index = FindIndex(table, key, hash & table->data->mask);
    if (index >= 0) {
        CopyKey(&value, *key);
        AssignKey(&table->data->entries[index].value, value);
        DestroyKey(&value, -1);
    } else {
        AddEntry(table, allocator, key, hash);
    }
}
}
#endif

#ifdef RESET_KEYS
struct KeyEntry {
    int key;
    int values[2];
};

struct KeyTable {
    KeyEntry* entries;
    int count;
    int last;
};

extern "C" void ResetKeys(KeyTable* table)
{
    int count = table->last + 1;
    for (int i = 0; i < count; i++)
        table->entries[i].key = -1;
    table->count &= 0x80000000;
}
#endif
