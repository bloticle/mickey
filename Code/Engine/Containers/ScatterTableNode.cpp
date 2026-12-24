// Construction and insertion for an open hash table whose entries are chained
// by index inside one block: next is -2 in a free entry and -1 at a chain end.
// The key and value types differ per table and remain opaque words here.
struct Entry {
    unsigned key;
    unsigned value;
};

struct Node {
    unsigned next;
    unsigned hash;
    Entry entry;
};

struct Block {
    unsigned used;
    unsigned mask;
    Node nodes[1];
};

struct Table {
    Block* block;
};

extern "C" {
void CopyEntry(Entry* self, const Entry* other);
Node* CopyNode(Node* self, Node* other);
Node* InitNode(Node* self, const Entry* entry, unsigned next);

#if defined(COPY_NODE)
Node* CopyNode(Node* self, Node* other)
{
    self->next = other->next;
    self->hash = other->hash;
    CopyEntry(&self->entry, &other->entry);
    return self;
}
#elif defined(INIT_NODE)
Node* InitNode(Node* self, const Entry* entry, unsigned next)
{
    self->next = next;
    CopyEntry(&self->entry, entry);
    return self;
}
#endif
}
