// Node pools with one list per group, and shared values looked up by key in a global map.
// Nodes move between the unused list and the list of the group that owns them. Names describe behaviour only.
extern "C" {
#if defined(RELEASE_NODE) || defined(ACQUIRE_NODE) || defined(ALLOCATE_POOL)
#ifndef NODE_DATA_BYTES
#define NODE_DATA_BYTES 16
#endif
struct Node {
    unsigned char data[NODE_DATA_BYTES];
    unsigned group;
    Node* next;
    Node* previous;
};
struct NodePool {
    Node* nodes;
    int capacity;
    int usedCount;
    Node* unused;
    Node* groups[1];
};
#endif

#ifdef RELEASE_NODE
void ReleaseNode(NodePool* pool, Node* node)
{
    if (pool->nodes == 0 || node == 0 || node < pool->nodes || node > pool->nodes + (pool->capacity - 1))
        return;
    if (node == pool->groups[node->group])
        pool->groups[node->group] = pool->groups[node->group]->next;
    if (node->previous != 0)
        node->previous->next = node->next;
    if (node->next != 0)
        node->next->previous = node->previous;
    node->previous = 0;
    node->next = pool->unused;
    if (pool->unused != 0)
        pool->unused->previous = node;
    pool->unused = node;
    --pool->usedCount;
}
#endif

#ifdef ACQUIRE_NODE
Node* AcquireNode(NodePool* pool, unsigned group)
{
    if (pool->nodes == 0 || pool->unused == 0 || group != 0)
        return 0;
    Node* node = pool->unused;
    if (node->next != 0)
        node->next->previous = 0;
    pool->unused = pool->unused->next;
    node->previous = 0;
    node->next = pool->groups[group];
    if (pool->groups[group] != 0)
        pool->groups[group]->previous = node;
    pool->groups[group] = node;
    node->group = group;
    ++pool->usedCount;
    return node;
}
#endif

#ifdef ALLOCATE_POOL
void FreePool(NodePool* pool);
void* AllocateAligned(unsigned size, unsigned alignment, unsigned* flags);
void LinkNodes(NodePool* pool);

bool AllocatePool(NodePool* pool, int capacity)
{
    FreePool(pool);
    pool->capacity = capacity;
    unsigned flags = 0;
    pool->nodes = (Node*)AllocateAligned(capacity * sizeof(Node), 32, &flags);
    if (pool->nodes == 0)
        return false;
    LinkNodes(pool);
    return true;
}
#endif

#ifdef ADVANCE_GENERATION
struct Cache {
    char first[0x20];
    char second[0x20];
    int generation;
};
struct Result {
    int words[4];
};
void Prepare(Result* result, void* table, const int* generation, void* const* value);
void Insert(Result* result, void* table, void* const* value, const int* generation);

// Zero is skipped so that it can mean "never stamped".
void AddValue(Cache* cache, void* value)
{
    Result prepared;
    Prepare(&prepared, cache->first, &cache->generation, &value);
    Result inserted;
    Insert(&inserted, cache->second, &value, &cache->generation);
    if (++cache->generation == 0)
        ++cache->generation;
}
#endif

}
