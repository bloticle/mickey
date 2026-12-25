// 2,176 B total across cluster 6a0bc694:
//   REL (5 x 272 B): fn_1_5E78, fn_1_26DAC, fn_1_2A770, fn_1_16B880, fn_1_20BE70
//   DOL (3 x 272 B): fn_80440118, fn_80443668, fn_8049FDFC
//
// BREAKTHROUGH: Returning SmartPtr by value matches every single instruction from
// cmpwi r7, 0 through blr (no stw r30, 0x8(r1), exact lwz r0/r5/r3, 0x8(r1) reloads).
// Remaining:
//   1. r6/r7 swap inside FindNode (8 words).
//   2. MWCC emits an out-of-line deleting destructor __dt for SmartPtr into .text;
//      needs linker dead-stripping or function-scoped matching in tools/recovered.py.
#include "Containers/RetainedPointer.h"

extern "C" {
struct ListNode {
    ListNode* next;
    unsigned int pad4;
    unsigned int key;
};

struct List {
    unsigned int pad0;
    ListNode* head;
};
}

namespace {
struct SmartPtr {
    RetainedObject* object;
    SmartPtr() : object(0) {}
    SmartPtr(const SmartPtr& other) : object(other.object) { if (object) object->Retain(); }
    ~SmartPtr() { if (object) object->Release(); }
};
}

extern "C" {
SmartPtr MakeFromNode(List* list, ListNode** node);

static inline ListNode* FindNode(List* list, const unsigned int* keyPtr)
{
    ListNode* cur = list->head;
    while (cur != 0) {
        ListNode* prev = cur;
        unsigned int key = *keyPtr;
        cur = cur->next;
        if (key == prev->key)
            return prev;
    }
    return 0;
}

SmartPtr FindAndRetain(List* list, const unsigned int* keyPtr)
{
    ListNode* found = FindNode(list, keyPtr);
    return (found != 0)
        ? MakeFromNode(list, &found)
        : *reinterpret_cast<const SmartPtr*>(keyPtr);
}
}
