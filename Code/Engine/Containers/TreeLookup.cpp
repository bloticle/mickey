// Ordered tree lookup: lower bound, find and access-or-insert.
// Key types are unknown, so keys are passed to the retail comparison by value.
struct TreeNode {
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    void* key;
};

struct Tree {
    int size;
    TreeNode* root;
    char compare;
};

struct TreeIterator {
    TreeNode* node;
};

#ifdef LOWER_BOUND
extern "C" {
bool IsLess(const char* compare, void* left, void* right);

TreeNode* LowerBound(const Tree* tree, void* const& key, TreeNode* node, TreeNode* result)
{
    while (node) {
        if (!IsLess(&tree->compare, node->key, key)) {
            result = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return result;
}
}
#endif

#ifdef FIND_NODE
extern "C" {
bool IsLess(const char* compare, void* left, void* right);
TreeNode* LowerBound(const Tree* tree, void* const& key, TreeNode* node, TreeNode* result);

void FindNode(TreeIterator* result, Tree* tree, void* const& key)
{
    TreeNode* end = (TreeNode*)&tree->root;
    TreeNode* node = LowerBound(tree, key, tree->root, end);
    if (node == (TreeNode*)&tree->root || IsLess(&tree->compare, key, node->key))
        result->node = (TreeNode*)&tree->root;
    else
        result->node = node;
}
}
#endif

#ifdef ACCESS_VALUE
struct MapEntry {
    int key;
    int value;
};

struct MapIterator {
    void* table;
    unsigned bucket;
    MapEntry* entry;
    unsigned position;
};

inline bool SamePosition(const MapIterator& left, const MapIterator& right)
{
    return left.table == right.table && left.bucket == right.bucket && left.entry == right.entry && left.position == right.position;
}

extern "C" {
extern const int DefaultValue;
void FindEntry(MapIterator* result, void* map, const int* key);
void EndEntry(MapIterator* result, void* map);
void InsertEntry(MapIterator* result, void* map, const int* key, const int* value);

int* AccessValue(void* map, const int* key)
{
    MapIterator entry;
    FindEntry(&entry, map, key);
    MapIterator end;
    EndEntry(&end, map);
    if (SamePosition(entry, end)) {
        MapIterator inserted;
        InsertEntry(&inserted, map, key, &DefaultValue);
        entry = inserted;
    }
    return &entry.entry->value;
}
}
#endif
