// Destroy a fixed pool of list nodes and return its storage to the engine
// allocator. One instance per element type; element names are unknown.
typedef void (*FreeFunction)(void*);

struct NodePool {
    const void* dispatch;
    void* nodes;
    void* first;
    void* last;
    void* available;
    int used;
    int capacity;
};

extern "C" {
extern const void* const PoolDispatch[];
extern FreeFunction freeMemory;
void DestroyNode(void* node, int release);
void ReleaseStorage(void* storage);
void fn_8000D664(void* elements, void (*destroy)(void*, int), void (*release)(void*), int flag);

NodePool* DestroyPool(NodePool* pool, int release)
{
    if (pool) {
        pool->dispatch = PoolDispatch;
        if (pool->capacity && pool->nodes)
            fn_8000D664(pool->nodes, DestroyNode, ReleaseStorage, 0);
        if (release > 0)
            freeMemory(pool);
    }
    return pool;
}
}
