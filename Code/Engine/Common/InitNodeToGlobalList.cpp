// Link a two-pointer list node relative to a global list head.

extern "C" {
struct ListNode {
    ListNode* next;
    ListNode* prev;
};

extern ListNode Head;

void InitNodeToGlobalList(ListNode* node)
{
    node->next = Head.prev;
    node->prev = &Head;
}
}
