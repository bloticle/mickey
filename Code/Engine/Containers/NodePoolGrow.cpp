// Adds nodes to a free-list pool, either as one block or one allocation per node.
// Growing by block is only legal while the pool is empty; otherwise it traps on address 0.
// The 12-byte node and the pool offsets come from the code. Class names are provisional.
extern "C" {
void* AllocateNodes(unsigned size, unsigned* flags);

struct PoolNode {
    int value[2];
    PoolNode* next;
};

struct NodePool {
    int unknown0[3];
    PoolNode* free;
    int unknown10[2];
    PoolNode* block;
};

void GrowNodePool(NodePool* pool, int count, unsigned singleBlock)
{
    if (singleBlock == 1) {
        if (pool->free != 0 || pool->block != 0)
            *(int*)0 = 0;
        unsigned flags = 0;
        pool->block = (PoolNode*)AllocateNodes(count * sizeof(PoolNode), &flags);
        for (int i = 0; i < count; i++) {
            PoolNode* node = &pool->block[i];
            node->next = pool->free;
            pool->free = node;
        }
    } else {
        int i = 0;
        if (count > 0) {
            for (; i < count; i++) {
                unsigned flags = 0;
                PoolNode* node = (PoolNode*)AllocateNodes(sizeof(PoolNode), &flags);
                node->next = pool->free;
                pool->free = node;
            }
        }
    }
}
}
