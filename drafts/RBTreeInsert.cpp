// Insert a new 16-byte node into an intrusive red-black tree and rebalance it.
// Matches 5 retail REL functions (336 bytes each = 1,680 bytes).

extern "C" {
extern const char ErrMaxSize[];
extern const char MsgFmt[];
extern const char ErrAllocFail[];

void LogError(const char* fmt, const char* msg, ...);
void Abort();
void* AllocMem(unsigned int bytes);
void FreeMem(void* ptr);

static inline const char* GetFmt() { return MsgFmt + 0xA0; }
static inline void ThrowError(const char* msg)
{
    LogError(GetFmt(), msg);
    Abort();
}

static inline void ThrowMaxSize()
{
    const char* msg = ErrMaxSize + 0xEDB;
    LogError(MsgFmt + 0xA0, msg);
    Abort();
}

struct TreeNode {
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    unsigned int value;
};

struct NodePtr {
    TreeNode* ptr;
};

struct NodeGuard {
    void* tree;
    TreeNode* node;
};

NodePtr* WrapNode(NodePtr* out, const unsigned char* tag, void* raw);
NodeGuard* MakeGuard(NodeGuard* out, void* tree, const NodePtr* nodePtr);
void Rebalance(TreeNode* node, TreeNode* root);

struct Tree {
    unsigned int size;
    TreeNode* root;
    TreeNode* first;
};

TreeNode* RBTreeInsert(Tree* self, TreeNode* parent, int insertLeft, int isFirst, const unsigned int* valuePtr)
{
    if (self->size == 0xFFFFFFFF) {
        ThrowMaxSize();
    }

    void* raw = AllocMem(sizeof(TreeNode));
    if (raw == 0) {
        ThrowError(ErrAllocFail);
    }

    unsigned char tag = 0;
    NodePtr tmp;
    NodePtr* p = WrapNode(&tmp, &tag, raw);
    TreeNode* rawPtr = p->ptr;
    NodeGuard guard;
    MakeGuard(&guard, &self->root, reinterpret_cast<const NodePtr*>(&rawPtr));

    TreeNode* node = guard.node;
    unsigned int* valSlot = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(node) + 0xC);
    if (valSlot != 0) {
        *valSlot = *valuePtr;
    }

    TreeNode* n = guard.node;
    guard.node = 0;
    n->right = 0;
    n->left = 0;
    TreeNode** parentSlot = &n->parent;
    if (parentSlot != 0) {
        *parentSlot = parent;
    }

    if (insertLeft) {
        parent->left = n;
    } else {
        parent->right = n;
    }

    self->size += 1;
    Rebalance(n, self->root);
    if (isFirst) {
        self->first = n;
    }

    if (guard.node != 0) {
        FreeMem(guard.node);
    }
    return n;
}
}
