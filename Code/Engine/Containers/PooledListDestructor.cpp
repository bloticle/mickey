// Deleting destructor of a doubly linked list whose nodes are released through
// a virtual allocator hook. The class name is provisional.
extern "C" {
void NiDeleteObject(void*, unsigned bytes);
extern const char listTable[];
}

struct ListNode {
    ListNode* next;
    ListNode* previous;
    void* value;
};

class PooledList {
public:
    virtual void Destroy();
    virtual ListNode* NewNode();
    virtual void DeleteNode(ListNode* node);

    ListNode* head;
    ListNode* tail;
    unsigned count;

    void SetTable(const void* table) { *(const void**)this = table; }

    void RemoveAll()
    {
        ListNode* node = head;
        while (node) {
            ListNode* current = node;
            node = node->next;
            DeleteNode(current);
        }
        count = 0;
        head = 0;
        tail = 0;
    }
};

inline void DestroyBase(PooledList* self)
{
    if (self) {
        self->SetTable(listTable);
        self->RemoveAll();
    }
}

extern "C" PooledList* DestroyList(PooledList* self, short deleting)
{
    if (self) {
        DestroyBase(self);
        if (deleting > 0)
            NiDeleteObject(self, sizeof(PooledList));
    }
    return self;
}
