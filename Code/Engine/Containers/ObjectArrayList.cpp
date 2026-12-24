// Destroys a singly linked list whose nodes each own an array of objects.
// The compiler inlines the recursive destructor several levels deep; class names are provisional.
#include "NiSystem/NiMemObject.h"

struct ArrayNode {
    void* items;
    int unknown4;
    ArrayNode* next;
};

extern "C" {
void DestroyItem(void* item, int release);
void DestroyArray(void* items, void (*destroy)(void*, int), void (*release)(void*), int flag);

void DeleteItems(void* items)
{
    DestroyArray(items, DestroyItem, NiDeleteArray, 1);
}

void* DestroyNode(ArrayNode* node, int release)
{
    if (node != 0) {
        DeleteItems(node->items);
        DestroyNode(node->next, 1);
        if (release > 0)
            NiDeleteObject(node, sizeof(ArrayNode));
    }
    return node;
}
}
