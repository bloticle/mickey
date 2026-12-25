// Clear two pointer fields on the second argument and delete it with a fixed size.

extern "C" {
void Delete(void* ptr, unsigned int size);

struct Node {
    void* vptr;
    unsigned int field4;
    unsigned int field8;
};

void ClearAndDeleteArg1(void* unused, Node* node)
{
    (void)unused;
    node->field8 = 0;
    node->field4 = 0;
    Delete(node, SIZE);
}
}
