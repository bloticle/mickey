// Store a key and a reference-counted value in a hash map entry.
#include "Containers/RetainedPointer.h"

struct Entry {
    Entry* next;
    const void* key;
    RetainedPointer value;
};

extern "C" void SetEntry(void* map, Entry* entry, const void* key, RetainedPointer value)
{
    entry->key = key;
    entry->value = value;
}
