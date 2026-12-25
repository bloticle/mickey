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

RetainedPointer* MakeFromNode(RetainedPointer* out, List* list, ListNode** node);

static inline ListNode* FindNode(List* list, const unsigned int* keyPtr)
{
    ListNode* cur = list->head;
    while (cur != 0) {
        ListNode* prev = cur;
        unsigned int curKey = cur->key;
        cur = cur->next;
        if (*keyPtr == curKey)
            return prev;
    }
    return 0;
}

void FindAndRetain(RetainedPointer* out, List* list, const unsigned int* keyPtr)
{
    ListNode* found = FindNode(list, keyPtr);
    bool hasTemp = false;
    RetainedPointer temp;
    const RetainedPointer& src = (found != 0)
        ? (*MakeFromNode(&temp, list, &found), hasTemp = true, temp)
        : *reinterpret_cast<const RetainedPointer*>(keyPtr);
    out->object = src.object;
    out->Retain();
    if (hasTemp)
        temp.Release();
}
}
