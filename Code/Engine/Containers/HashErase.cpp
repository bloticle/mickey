// Remove one key from the hash table embedded in an owner object. The owner is
// told about the value first, then the node returns to the table's free list.
#include "Containers/HashTable.h"

typedef unsigned short Index;
typedef HashTable<unsigned, unsigned> Table;
typedef Table::Node Node;

struct Position {
    Table* owner;
    unsigned bucket;
    Node* current;
    bool operator==(const Position& other) const {
        return owner == other.owner && bucket == other.bucket && current == other.current;
    }
};
struct Iterator : Position {
    Node* previous;
    bool operator==(const Iterator& other) const {
        return Position::operator==(other) && previous == other.previous;
    }
};
struct Owner {
    char unknown00[32];
    Table table;
};

extern "C" {
void Find(Iterator* out, Table* table, const unsigned& key);
void End(Iterator* out, Table* table);
void ReleaseValue(Owner* owner, unsigned* value);

inline void EraseNode(Iterator& at)
{
    Iterator end;
    End(&end, at.owner);
    if (at == end)
        return;
    if (at.previous)
        at.previous->next = at.current->next;
    else
        at.owner->buckets[Index(at.bucket)] = at.current->next;
    Node* removed = at.current;
    at.current = removed->next;
    while (!at.current) {
        at.previous = 0;
        if (++at.bucket >= at.owner->count)
            break;
        at.current = at.owner->buckets[Index(at.bucket)];
    }
    removed->next = at.owner->available;
    at.owner->available = removed;
    --at.owner->size;
}

void EraseKey(Owner* owner, unsigned key)
{
    Iterator found;
    Iterator end;
    Find(&found, &owner->table, key);
    End(&end, &owner->table);
    if (!(found == end)) {
        ReleaseValue(owner, &found.current->value);
        EraseNode(found);
    }
}
}
