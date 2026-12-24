// Look up a string key in an open hash set. The hash runs over the characters
// that follow the length word, starting from the seed 0x1505.
struct TextData {
    unsigned length;
    unsigned references;
    char text[1];
};
struct TextKey {
    void* node;
};
struct Table {
    unsigned count;
    unsigned mask;
};
struct StringSet {
    Table* table;
};

extern "C" {
TextData* GetTextData(void* node);
unsigned HashBytes(const char* bytes, unsigned length, unsigned seed);
int FindFrom(const StringSet* set, const TextKey* key, unsigned index);

int FindString(StringSet* set, const TextKey& key)
{
    if (!set->table)
        return -1;
    unsigned length = GetTextData(key.node)->length & 0x7FFFFFFF;
    unsigned hash = HashBytes(GetTextData(key.node)->text, length, 0x1505);
    return FindFrom(set, &key, set->table->mask & hash);
}
}
