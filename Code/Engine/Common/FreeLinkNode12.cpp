// Clear two link fields on a 12-byte node and tail-call NiDeleteObject(node, 0xC).

extern "C" {
struct LinkNode12 {
    unsigned int val;
    void* prev;
    void* next;
};

void NiDeleteObject(void* ptr, unsigned int size);

void FreeLinkNode12(void* /*alloc*/, LinkNode12* node)
{
    node->next = 0;
    node->prev = 0;
    NiDeleteObject(node, 0xC);
}
}
