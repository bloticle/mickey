// Membership tests and removal for chained hash tables with 16-bit bucket counts.
// Removed nodes go to the table's free list. The next link follows the value.
#include "Containers/HashTable.h"

typedef unsigned short Index;
#ifdef VALUE_BYTES
struct Value { unsigned char data[VALUE_BYTES]; };
#elif defined(WIDE_VALUE)
struct Value {
    unsigned words[2];
};
#else
typedef unsigned Value;
#endif
typedef HashTable<unsigned, Value> Table;
typedef Table::Node Node;

extern "C" {
void DestroyPayload(void* payload, int mode);

#ifdef CONTAINS
// The table is const here: that lets the compiler read the count before saving registers.
int ContainsKey(const Table* table, const unsigned& key)
{
    Index count = table->count;
    if (!count)
        return 0;
    unsigned hash = table->hash(key);
    Node* node = table->buckets[Index(hash % table->count)];
    while (node) {
        if (table->equal(node->key, key))
            return 1;
        node = node->next;
    }
    return 0;
}
#endif

#ifdef REMOVE_KEY
int RemoveKey(Table* table, const unsigned& key)
{
    if (!table->count)
        return 0;
    unsigned bucket = table->hash(key) % table->count;
    Node* node;
    Node* previous = 0;
    node = table->buckets[Index(bucket)];
    while (node) {
        if (table->equal(node->key, key)) {
            if (previous)
                previous->next = node->next;
            else
                table->buckets[Index(bucket)] = node->next;
            node->next = table->available;
            table->available = node;
#ifdef DestroyPayload
            if (node)
#ifdef DESTROY_VALUE_ONLY
                DestroyPayload(&node->value, -1);
#else
                DestroyPayload(node, -1);
#endif
#endif
            --table->size;
            return 1;
        }
        previous = node;
        node = node->next;
    }
    return 0;
}
#endif

#ifdef ERASE_AT
struct Position {
    Table* table;
    unsigned bucket;
    Node* current;
    Node* previous;
};
struct BucketArray;

void InitEnd(Position* out, Table* table);
int SamePosition(const Position* a, const Position* b);
Node** BucketAt(Node*** buckets, unsigned index);
unsigned BucketCount(Node*** buckets);

int EraseAt(void*, Position* at)
{
    Position end;
    InitEnd(&end, at->table);
    if (SamePosition(at, &end))
        return 0;
    if (at->previous) {
        at->previous->next = at->current->next;
    } else {
        Node* next = at->current->next;
        *BucketAt(&at->table->buckets, at->bucket) = next;
    }
    Node* removed = at->current;
    at->current = removed->next;
    while (!at->current) {
        unsigned next = at->bucket + 1;
        at->previous = 0;
        at->bucket = next;
        if (next >= BucketCount(&at->table->buckets))
            break;
        at->current = *BucketAt(&at->table->buckets, next);
    }
    removed->next = at->table->available;
    at->table->available = removed;
    DestroyPayload(at->table->available, -1);
    --at->table->size;
    return 1;
}
#endif
}
