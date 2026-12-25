// Prepend a static Havok registry node onto a singly-linked global list.

extern "C" {
struct HkRegNode {
    char* name;
    void (*create)();
    HkRegNode* next;
    void* target;
};

extern HkRegNode* ListHead;
extern HkRegNode NodeSlot;
extern char NodeName[];
extern void* NodeTarget;
void NodeCreate();

static inline void LinkNode(HkRegNode* node, char* name, void (*create)(), void* target)
{
    node->name = name;
    node->create = create;
    node->next = ListHead;
    ListHead = node;
    node->target = target;
}

void RegisterHkNode()
{
    LinkNode(&NodeSlot, NodeName, NodeCreate, &NodeTarget);
}
}
