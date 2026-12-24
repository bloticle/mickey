// Store a string key and a reference-counted value in a hash map entry. Maps that own
// their keys duplicate the string first.
#include "Containers/RetainedPointer.h"

struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};

struct Entry {
    Entry* next;
    const char* key;
    RetainedPointer value;
};

struct StringMap {
    const void* dispatch;
    unsigned bucketCount;
    Entry** buckets;
    unsigned entryCount;
    bool copiesKeys;
};

extern "C" {
void* fn_80500264(unsigned bytes, const AllocationHint& hint);
unsigned strlen(const char* text);
char* strncpy(char* target, const char* source, unsigned count);
}

inline char* CopyString(char* target, unsigned size, const char* source)
{
    unsigned length = strlen(source);
    char* result = strncpy(target, source, size <= length ? size : length + 1);
    *(result + size - 1) = 0;
    return result;
}

extern "C" void SetEntry(StringMap* map, Entry* entry, const char* key, RetainedPointer value)
{
    if (map->copiesKeys) {
        unsigned size = strlen(key) + 1;
        char* copy = (char*)fn_80500264(size, AllocationHint());
        entry->key = copy;
        CopyString(copy, size, key);
    } else {
        entry->key = key;
    }
    entry->value = value;
}
