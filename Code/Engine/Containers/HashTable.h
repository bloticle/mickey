#pragma once

// Four-byte keys and values in the two entity maps. The read iterator has
// three fields. The mutable iterator also carries the previous chain node.
template <class Key, class Value>
struct HashTable {
    struct Node {
        Key key;
        Value value;
        Node* next;
    };
    struct Position {
        HashTable* owner;
        unsigned bucket;
        Node* current;

        bool AtEnd(HashTable& table) const {
            unsigned end = table.count;
            return owner == &table && bucket == end && !current;
        }
    };

    const void* methods;
    unsigned (*hash)(const Key&);
    int (*equal)(const Key&, const Key&);
    Node* available;
    Node** buckets;
    unsigned short count;
    unsigned short capacity;
    Node* pool;
    unsigned size;
};
