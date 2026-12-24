// Closed hash table with chained entries. The table block starts with an entry count and a
// size mask; a chain link of -2 marks an empty entry. Entry payload types are unknown.
extern "C" {
struct HashEntry {
    int next;
    int hash;
    void* value;
};
struct HashTableBlock {
    unsigned count;
    unsigned sizeMask;
    HashEntry entries[1];
};
struct HashSet {
    HashTableBlock* table;
};
struct Position {
    HashSet* set;
    int index;
    Position() {}
    Position(HashSet* owner, int at) : set(owner), index(at) {}
};

int FindIndex(HashSet* set, const void* key);
void HeapFree(void* data);
void DestroyValue(void* value, int release);

#ifdef FIND
Position Find(HashSet* set, const void* key)
{
    int index = FindIndex(set, key);
    if (index >= 0)
        return Position(set, index);
    return Position(0, 0);
}
#endif

#ifdef FIND_INDEX
struct HashedName {
    int unknown0[3];
    unsigned hash;
};
struct NameKey {
    const HashedName* const* name;
};
int FindIndexInChain(HashSet* set, const NameKey* key, unsigned bucket);

int FindNameIndex(HashSet* set, const NameKey* key)
{
    if (set->table == 0)
        return -1;
    return FindIndexInChain(set, key, set->table->sizeMask & (*key->name)->hash);
}
#endif

#ifdef FIND_WITH_KEY
struct Key;
void ResolveKey(Key* key);
Position FindResolved(HashSet* set, Key* const* key);

Position FindByKey(HashSet* set, Key* key)
{
    ResolveKey(key);
    return FindResolved(set, &key);
}
#endif

#ifdef FIND_EITHER
struct Key;
Position FindFirst(HashSet* set, Key* key);
Position FindSecond(HashSet* set, Key* key);

Position FindEither(HashSet* set, Key* key, bool first)
{
    return first ? FindFirst(set, key) : FindSecond(set, key);
}
#endif

#ifdef GET_VALUE
struct WideEntry {
    int next;
    int unknown4;
    int value[3];
};
struct WideTable {
    unsigned count;
    unsigned sizeMask;
    WideEntry entries[1];
};
struct WideSet {
    WideTable* table;
};
int FindWideIndex(WideSet* set, const void* key);

int* GetValue(WideSet* set, const void* key)
{
    int index = FindWideIndex(set, key);
    if (index >= 0)
        return set->table->entries[index].value;
    return 0;
}
#endif

#ifdef GET_SECOND
struct Pair {
    void* first;
    void* second;
};
Pair* GetPair(HashSet* set, const void* key);

void** GetSecond(HashSet* set, const void* key)
{
    Pair* pair = GetPair(set, key);
    if (pair != 0)
        return &pair->second;
    return 0;
}
#endif

#ifdef DESTROY_SET
HashSet* DestroySet(HashSet* self, int release)
{
    if (self != 0) {
        if (self->table != 0) {
            for (unsigned i = 0, mask = self->table->sizeMask; i <= mask; i++) {
                HashEntry* entry = &self->table->entries[i];
                if (entry->next != -2) {
                    if (&entry->value != 0)
                        DestroyValue(&entry->value, -1);
                    entry->next = -2;
                }
            }
            HeapFree(self->table);
            self->table = 0;
        }
        if (release > 0)
            HeapFree(self);
    }
    return self;
}
#endif

#ifdef DESTROY_PAIR_SET
struct PairEntry {
    int next;
    int pair[3];
};
struct PairTable {
    unsigned count;
    unsigned sizeMask;
    PairEntry entries[1];
};
struct PairSet {
    PairTable* table;
};
void DestroyPair(int* pair, int release);

PairSet* DestroyPairSet(PairSet* self, int release)
{
    if (self != 0) {
        if (self->table != 0) {
            for (unsigned i = 0, mask = self->table->sizeMask; i <= mask; i++) {
                PairEntry* entry = &self->table->entries[i];
                if (entry->next != -2) {
                    DestroyPair(entry->pair, -1);
                    entry->next = -2;
                }
            }
            HeapFree(self->table);
            self->table = 0;
        }
        if (release > 0)
            HeapFree(self);
    }
    return self;
}
#endif

#ifdef CLEAR_PAIR_SET
struct PairEntry {
    int next;
    int pair[3];
};
struct PairTable {
    unsigned count;
    unsigned sizeMask;
    PairEntry entries[1];
};
struct PairSet {
    PairTable* table;
};
void DestroyPair(int* pair, int release);

void ClearPairSet(PairSet* self)
{
    if (self->table != 0) {
        for (unsigned i = 0, mask = self->table->sizeMask; i <= mask; i++) {
            PairEntry* entry = &self->table->entries[i];
            if (entry->next != -2) {
                DestroyPair(entry->pair, -1);
                entry->next = -2;
            }
        }
        HeapFree(self->table);
        self->table = 0;
    }
}
#endif

#ifdef GET_PAIR_VALUE
struct PairEntry {
    int next;
    int pair[3];
};
struct PairTable {
    unsigned count;
    unsigned sizeMask;
    PairEntry entries[1];
};
struct PairSet {
    PairTable* table;
};
int FindPairIndex(PairSet* set, const void* key);

int* GetPairValue(PairSet* set, const void* key)
{
    int index = FindPairIndex(set, key);
    if (index >= 0)
        return set->table->entries[index].pair;
    return 0;
}
#endif

#ifdef TRY_GET_BYTE
struct ByteEntry {
    int key;
    char value;
};
ByteEntry* FindEntry(HashSet* set, const void* key);

bool TryGet(HashSet* set, const void* key, char* value)
{
    ByteEntry* entry = FindEntry(set, key);
    if (entry != 0) {
        if (value != 0)
            *value = entry->value;
        return true;
    }
    return false;
}
#endif

}
