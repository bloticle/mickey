// Search a list of tables for a key and copy out the pair stored at the match,
// optionally requiring a particular second word. Types are unidentified.
struct Pair {
    int first;
    int second;
};

struct TableData {
    char header[0x1C];
    Pair* pairs;
};

struct Table {
    TableData* data;
};

struct TableOwner {
    char header[0xF4];
    Table** tables;
    unsigned capacity;
    unsigned count;

    bool Locate(int a, int b, unsigned& table, unsigned& entry);
};

extern "C" unsigned FindEntry(Table* table, int a, int b);

inline bool TableOwner::Locate(int a, int b, unsigned& table, unsigned& entry)
{
    for (table = 0; table < count; ++table) {
        entry = FindEntry(tables[table], a, b);
        if (entry != 0xFFFFFFFF)
            return true;
    }
    table = 0xFFFFFFFF;
    entry = 0xFFFFFFFF;
    return false;
}

extern "C" bool LookupPair(TableOwner* self, int a, int b, int second, Table** table, Pair* pair)
{
    unsigned index;
    unsigned entry;
    *table = 0;
    if (self->Locate(a, b, index, entry)) {
        Pair* source;
        Table* found = self->tables[index];
        source = &found->data->pairs[entry];
        if (second) {
            if (second == source->second) {
                *table = found;
                *pair = *source;
                return true;
            }
            return false;
        }
        *table = found;
        *pair = *source;
        return true;
    }
    return false;
}
