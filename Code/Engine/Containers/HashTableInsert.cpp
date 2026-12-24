// Insert a key and value in a chained hash table and return a mutable iterator.
// NAMED_KEY selects tables keyed by an interned engine string; the others use
// a plain word. Key and value types beyond their size are unknown.
#include "Name.h"

struct AllocationHint { int kind; };

#ifdef NAMED_KEY
struct Key : Name {
    Key() { text = emptyName; }
};
inline void AssignKey(Key* out, const Key& key) { CopyInternedName(out, key); }
#else
struct Key { unsigned id; };
inline void AssignKey(Key* out, const Key& key) { *out = key; }
#endif

struct Node {
    Key key;
    unsigned value;
    Node* next;
};

struct Table {
    const void* dispatch;
    unsigned (*hash)(const Key&);
    int (*equal)(const Key&, const Key&);
    Node* available;
    Node** buckets;
    unsigned short count;
    unsigned short capacity;
    int fixedSize;
    unsigned size;

    int BucketCount() const { return capacity; }
};

struct Iterator {
    Table* owner;
    unsigned bucket;
    Node* current;
    Node* previous;

    Iterator(Table* table, unsigned index, Node* node, Node* before)
        : owner(table), bucket(index), current(node), previous(before) {}
    Iterator(const Iterator&);
};

extern "C" {
void* fn_80500264(unsigned bytes, const AllocationHint& hint);
void GrowTable(Table* table, int buckets);
unsigned LinkNode(Table* table, Node* node);
}

inline void* operator new(unsigned long, Node* node) { return node; }

inline Node* TakeNode(Table* table)
{
    Node* node = 0;
    if (table->available == 0) {
        if (table->fixedSize) {
            *(int*)0 = 0;
        } else {
            AllocationHint hint = { 0 };
            node = (Node*)fn_80500264(sizeof(Node), hint);
        }
    } else {
        node = table->available;
        table->available = node->next;
    }
#ifdef NAMED_KEY
    new (node) Node;
#endif
    node->next = 0;
    return node;
}

extern "C" Iterator InsertEntry(Table* table, const Key& key, const unsigned& value)
{
    if (table->BucketCount() <= 1)
        GrowTable(table, 8);
    Node* node = TakeNode(table);
    AssignKey(&node->key, key);
    node->value = value;
    table->size++;
    return Iterator(table, LinkNode(table, node), node, 0);
}
