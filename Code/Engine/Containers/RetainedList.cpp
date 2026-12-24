// Doubly linked list of reference-counted objects: node release and the three
// removal operations. One template instance per element type. The last two take
// the caller's return slot as a pointer, because a local owner is released
// after the result has been constructed.
#include "Containers/RetainedPointer.h"

struct Node {
    Node* next;
    Node* previous;
    RetainedPointer value;
};

struct RetainedList {
    virtual ~RetainedList();
    virtual Node* AllocateNode();
    virtual void FreeNode(Node* node);

    Node* head;
    Node* tail;
    int count;

    static const RetainedPointer& GetNext(Node*& position)
    {
        Node* node = position;
        position = node->next;
        return node->value;
    }

    Node* FindNode(const RetainedPointer& value)
    {
        Node* position = head;
        while (position) {
            Node* current = position;
            const RetainedPointer& candidate = GetNext(position);
            if (value.object == candidate.object)
                return current;
        }
        return 0;
    }
};

// Uninitialized storage for a returned owner.
struct PointerSlot {
    RetainedObject* object;
};

inline void ConstructCopy(RetainedPointer* slot, const PointerSlot& source)
{
    slot->object = source.object;
    slot->Retain();
}

// Reads the pointer again after interrupts are disabled.
inline void ReleaseOwner(PointerSlot& owner)
{
    if (owner.object) {
        bool enabled = OSDisableInterrupts() != 0;
        unsigned remaining = --owner.object->references;
        OSRestoreInterrupts(enabled);
        if (remaining == 0)
            owner.object->DeleteThis();
    }
}

extern "C" {
void NiDeleteObject(void* object, unsigned bytes);
void RemoveNode(RetainedPointer* result, RetainedList* list, Node*& position);

#ifdef REMOVE_NODE
void RemoveHead(RetainedPointer* result, RetainedList* list);
void RemoveTail(RetainedPointer* result, RetainedList* list);
#endif

#ifdef FREE_NODE
struct NodeOwner {
    const void* dispatch;
};
void FreeListNode(NodeOwner*, Node* node)
{
    node->value = RetainedPointer(0);
    node->previous = 0;
    NiDeleteObject(node, sizeof(Node));
}
#endif

#ifdef REMOVE_HEAD
RetainedPointer RemoveHead(RetainedList* list)
{
    Node* node = list->head;
    list->head = node->next;
    if (list->head)
        list->head->previous = 0;
    else
        list->tail = 0;
    RetainedPointer value = node->value;
    list->FreeNode(node);
    list->count--;
    return value;
}
#endif

#ifdef REMOVE_TAIL
RetainedPointer RemoveTail(RetainedList* list)
{
    Node* node = list->tail;
    list->tail = node->previous;
    if (list->tail)
        list->tail->next = 0;
    else
        list->head = 0;
    RetainedPointer value = node->value;
    list->FreeNode(node);
    list->count--;
    return value;
}
#endif

#ifdef REMOVE_NODE
void RemoveNode(RetainedPointer* result, RetainedList* list, Node*& position)
{
    Node* node = position;
    if (node == list->head) {
        position = node->next;
        RemoveHead(result, list);
        return;
    }
    if (node == list->tail) {
        position = 0;
        RemoveTail(result, list);
        return;
    }
    Node* previous = node->previous;
    Node* next = node->next;
    position = next;
    if (previous)
        previous->next = next;
    if (next)
        next->previous = previous;
    RetainedPointer value(node->value);
    list->FreeNode(node);
    list->count--;
    ConstructCopy(result, (PointerSlot&)value);
    value.Release();
}
#endif

}
