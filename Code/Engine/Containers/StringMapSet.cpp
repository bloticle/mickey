// Insert or replace a reference-counted value in a hash map keyed by C strings.
// Entry allocation and assignment go through the map's virtual functions.
#include "Containers/RetainedPointer.h"

struct Entry {
    Entry* next;
    const char* key;
    RetainedPointer value;
};

class StringMap {
public:
    virtual ~StringMap();
    virtual void SetEntry(Entry* entry, const char* key, const RetainedPointer* value);
    virtual void ClearEntry(Entry* entry);
    virtual Entry* NewEntry();

    unsigned bucketCount;
    Entry** buckets;
    unsigned entryCount;
};

extern "C" int strcmp(const char* left, const char* right);

inline unsigned BucketOf(const char* key, unsigned bucketCount)
{
    unsigned hash = 0;
    while (*key)
        hash = (hash << 5) + hash + *key++;
    return hash % bucketCount;
}

inline bool KeysEqual(const char* left, const char* right)
{
    return strcmp(left, right) == 0;
}

// The setter receives a counted temporary that lives only for the call.
inline void Forward(StringMap* map, Entry* entry, const char* key, const RetainedPointer& copy)
{
    map->SetEntry(entry, key, &copy);
    copy.Release();
}

extern "C" void SetAt(StringMap* map, const char* key, const RetainedPointer& value)
{
    unsigned bucket = BucketOf(key, map->bucketCount);
    Entry* entry = map->buckets[bucket];
    while (entry) {
        if (KeysEqual(key, entry->key)) {
            entry->value = value;
            return;
        }
        entry = entry->next;
    }
    entry = map->NewEntry();
    Forward(map, entry, key, RetainedPointer(value));
    entry->next = map->buckets[bucket];
    map->buckets[bucket] = entry;
    map->entryCount++;
}
