// Subscript operator of a chained hash table: find the key, or insert it with
// an empty value, and return the stored value.
struct Table;
struct Node {
    unsigned key;
    unsigned value;
};

struct Position {
    Table* owner;
    unsigned bucket;
    Node* current;
    Node* previous;

    Position(const Position&);
    Position& operator=(const Position& other)
    {
        owner = other.owner;
        bucket = other.bucket;
        current = other.current;
        previous = other.previous;
        return *this;
    }
    bool operator==(const Position& other) const
    {
        return owner == other.owner && bucket == other.bucket
            && current == other.current && previous == other.previous;
    }
};

// Array-like default value: no storage, no elements.
struct EmptyValue {
    void* data;
    unsigned short size;
    unsigned short capacity;
    EmptyValue() : data(0), size(0), capacity(0) {}
};

extern "C" {
Position Find(Table* table, const unsigned& key);
Position End(Table* table);
Position Insert(Table* table, const unsigned& key, const EmptyValue& value);
void ReleaseValue(EmptyValue* value);

unsigned* Subscript(Table* table, const unsigned& key)
{
    Position found = Find(table, key);
    if (found == End(table)) {
        EmptyValue empty;
        found = Insert(table, key, empty);
        ReleaseValue(&empty);
    }
    return &found.current->value;
}
}
