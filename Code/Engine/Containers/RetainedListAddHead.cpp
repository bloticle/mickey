// Add a reference-counted object to the front of a doubly linked list. Nodes come from
// the list's own virtual allocator.
#include "Containers/RetainedPointer.h"

struct Node {
    Node* next;
    Node* previous;
    RetainedPointer value;
};

class RetainedList {
public:
    virtual ~RetainedList();
    virtual Node* NewNode();

    Node* head;
    Node* tail;
    unsigned count;
};

extern "C" void AddHead(RetainedList* list, const RetainedPointer& value)
{
    Node* node = list->NewNode();
    node->value = value;
    node->previous = 0;
    node->next = list->head;
    if (list->head)
        list->head->previous = node;
    else
        list->tail = node;
    list->head = node;
    list->count++;
}
