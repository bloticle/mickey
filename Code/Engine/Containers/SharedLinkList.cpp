// Append a reference-counted link to a list whose nodes come from a virtual
// allocator hook.
#include "Containers/SharedLink.h"

struct SharedListNode {
    SharedListNode* next;
    SharedListNode* previous;
    SharedLink value;
};

class SharedLinkList {
public:
    virtual void Destroy();
    virtual SharedListNode* NewNode();
    virtual void DeleteNode(SharedListNode* node);

    SharedListNode* head;
    SharedListNode* tail;
    unsigned count;
};

extern "C" void AddTail(SharedLinkList* self, const SharedLink& value)
{
    SharedListNode* node = self->NewNode();
    node->value = value;
    node->next = 0;
    node->previous = self->tail;
    if (self->tail)
        self->tail->next = node;
    else
        self->head = node;
    self->tail = node;
    ++self->count;
}
