// Free a binary tree node by node. Each node starts with its two children.
struct TreeNode {
    TreeNode* left;
    TreeNode* right;
};
struct Tree {
    int unknown;
    TreeNode* root;
};

extern "C" {
void FreeObject(void* object);
void FreeSubtree(Tree* tree, TreeNode* node);

#ifdef FREE_SUBTREE
void FreeSubtree(Tree* tree, TreeNode* node)
{
    if (node->left)
        FreeSubtree(tree, node->left);
    if (node->right)
        FreeSubtree(tree, node->right);
    FreeObject(node);
}
#endif

#ifdef DESTROY_TREE
inline void Clear(Tree* tree)
{
    if (tree->root)
        FreeSubtree(tree, tree->root);
}

Tree* DestroyTree(Tree* tree, int release)
{
    if (tree) {
        Clear(tree);
        if (release > 0)
            FreeObject(tree);
    }
    return tree;
}
#endif
}
