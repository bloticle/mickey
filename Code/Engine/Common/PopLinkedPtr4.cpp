// Advance a singly-linked list head pointer at +0x4 if non-null.

extern "C" {
struct LinkNode {
    unsigned int pad0;
    LinkNode* next;
};

void PopLinkedPtr4(LinkNode* head)
{
    LinkNode* cur = head->next;
    if (cur != 0)
        head->next = cur->next;
}
}
