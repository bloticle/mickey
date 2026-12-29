// Hash map lookups that return a four-word position: map, bucket, node and the
// node before it. The indexing operator inserts an empty value when the key is
// missing. The string variant folds case through the current locale.
typedef unsigned short Index;

struct Position {
    void* map;
    unsigned bucket;
    void* node;
    void* previous;

    Position(void* owner, unsigned index, void* current, void* before)
        : map(owner), bucket(index), node(current), previous(before)
    {
    }

    bool operator==(const Position& other) const
    {
        return map == other.map && bucket == other.bucket && node == other.node && previous == other.previous;
    }
};

#ifndef STRING_VALUE_BYTES
#define STRING_VALUE_BYTES 4
#endif
struct StringNode {
    const char* key;
    unsigned char value[STRING_VALUE_BYTES];
    StringNode* next;
};

struct StringMap {
    void* hash;
    void* equal;
    void* pool;
    void* freeNodes;
    StringNode** buckets;
    Index bucketCount;
};

struct CharacterTables {
    int words[4];
    const unsigned char* lower;
};
struct Locale {
    int words[14];
    CharacterTables* characters;
};

extern "C" {
Position Find(void* map, const unsigned& key);
Position End(void* map);
Position Insert(void* map, const unsigned& key, const unsigned& value);
int CompareIgnoreCase(const char* a, const char* b);
extern Locale _current_locale;
}

#if defined(FIND_STRING)
inline int ToLower(int c)
{
    return (c < 0 || c > 0xFF) ? c : _current_locale.characters->lower[c];
}

inline unsigned HashString(const char* text)
{
    unsigned hash = 0x1505;
    if (text) {
        while (*text) {
            int c = ToLower(*text++);
            hash = (hash << 5) + hash + c;
        }
    }
    return hash;
}

inline bool SameString(const char* a, const char* b)
{
    if (a == 0 || b == 0)
        return a == b;
    return CompareIgnoreCase(a, b) == 0;
}

extern "C" Position FindString(StringMap* self, const char* key)
{
    if (self->bucketCount == 0)
        return End(self);
    unsigned bucket = HashString(key) % self->bucketCount;
    StringNode* previous = 0;
    StringNode* node = self->buckets[(Index)bucket];
    while (node) {
        if (SameString(node->key, key)) {
            return Position(self, bucket, node, previous);
        }
        previous = node;
        node = node->next;
    }
    return End(self);
}
#else
extern "C" unsigned* Access(void* self, const unsigned& key)
{
    Position position = Find(self, key);
    if (position == End(self)) {
        unsigned empty = 0;
        position = Insert(self, key, empty);
    }
    return (unsigned*)position.node + 1;
}
#endif
