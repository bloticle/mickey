// Insert a name and a counted link into a pooled hash map and return the
// position of the new node. The map class is unidentified.
#include "Name.h"
#include "Containers/SharedLink.h"

struct NamedNode {
    Name key;
    SharedObject* value;
    NamedNode* next;

    NamedNode()
    {
        key.text = emptyName;
        value = 0;
        if (value)
            value->AddReference();
    }
};

struct NamedLinkMap {
    void* hash;
    void* equal;
    void* pool;
    NamedNode* freeNodes;
    NamedNode** buckets;
    unsigned short bucketCount;
    unsigned short nodeCapacity;
    int fixedSize;
    unsigned count;

    NamedNode* TakeNode();
};

struct Position {
    NamedLinkMap* map;
    unsigned bucket;
    NamedNode* node;
    NamedNode* previous;

    Position(NamedLinkMap* owner, unsigned index, NamedNode* current, NamedNode* before)
        : map(owner), bucket(index), node(current), previous(before)
    {
    }
};

extern "C" {
void GrowPool(NamedLinkMap* map, int count);
void* AllocateNode(unsigned bytes, const unsigned& tag);
unsigned LinkNode(NamedLinkMap* map, NamedNode* node);
}

inline void* operator new(unsigned long, void* memory) { return memory; }

inline NamedNode* NamedLinkMap::TakeNode()
{
    NamedNode* node = 0;
    if (freeNodes == 0) {
        if (fixedSize) {
            *(int*)0 = 0;
        } else {
            unsigned tag = 0;
            node = (NamedNode*)AllocateNode(sizeof(NamedNode), tag);
        }
    } else {
        node = freeNodes;
        freeNodes = node->next;
    }
    new (node) NamedNode;
    return node;
}

extern "C" Position Insert(NamedLinkMap* self, const Name& key, const SharedLink& value)
{
    if ((int)self->nodeCapacity <= 1)
        GrowPool(self, 8);
    NamedNode* node = self->TakeNode();
    node->next = 0;
    CopyInternedName(&node->key, key);
    (SharedLink&)node->value = value;
    ++self->count;
    return Position(self, LinkNode(self, node), node, 0);
}
