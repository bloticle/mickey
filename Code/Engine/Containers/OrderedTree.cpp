// Red-black tree operations: find the insertion point, insert a unique key, and erase.
// The two result flags are loaded from per-type one-byte constants in the retail data.
extern "C" {
struct Node {
    Node* left;
    Node* right;
    Node* parent;
    unsigned key;
};
struct Compare {
    char unknown;
};
struct Tree {
    int count;
    Node* root;
    union {
        Node* leftmost;
        Compare compare;
    };
};
struct Iterator {
    Node* node;
    Iterator() {}
    Iterator(Node* at) : node(at) {}
    Iterator(const Iterator& other) : node(other.node) {}
};
struct InsertResult {
    Iterator position;
    bool inserted;
    InsertResult(const Iterator& at, const bool& added) : position(at), inserted(added) {}
};

bool IsLess(const Compare* compare, unsigned a, unsigned b);
Node* FindInsertPoint(Tree* tree, const unsigned& key, Node*& candidate, bool& toLeft, bool& toLeftmost);
Node* InsertAt(Tree* tree, Node* parent, bool toLeft, bool toLeftmost, const unsigned& key);

#ifdef FIND_POINT
Node* FindInsertPoint(Tree* tree, const unsigned& key, Node*& candidate, bool& toLeft, bool& toLeftmost)
{
    Node* parent = (Node*)&tree->root;
    candidate = 0;
    Node* node = tree->root;
    toLeft = true;
    toLeftmost = true;
    while (node != 0) {
        parent = node;
        if (IsLess(&tree->compare, key, node->key)) {
            node = node->left;
            toLeft = true;
        } else {
            candidate = node;
            node = node->right;
            toLeft = false;
            toLeftmost = false;
        }
    }
    return parent;
}
#endif

#ifdef INSERT
extern bool kInserted;
extern bool kExisting;

InsertResult Insert(Tree* tree, const unsigned& key)
{
    Node* candidate;
    bool toLeft;
    bool toLeftmost;
    Node* parent = FindInsertPoint(tree, key, candidate, toLeft, toLeftmost);
    if (candidate == 0 || IsLess(&tree->compare, candidate->key, key))
        return InsertResult(InsertAt(tree, parent, toLeft, toLeftmost, key), kInserted);
    return InsertResult(candidate, kExisting);
}
#endif

#ifdef ERASE
void Advance(Iterator* position);
Node* Unlink(Node* node, Node* root);
void FreeNode(Node* node);

Iterator Erase(Tree* tree, Iterator position)
{
    Node* node = position.node;
    if (node == tree->leftmost) {
        Advance(&position);
        tree->leftmost = position.node;
    }
    Iterator next(Unlink(node, tree->root));
    FreeNode(node);
    --tree->count;
    return next;
}
#endif
}
