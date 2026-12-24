// Return a block of a fixed size to the current thread's heap; null is ignored.
class Heap {
public:
    virtual ~Heap();
    virtual void* Allocate(int size);
    virtual void Free(void* block, int size);
};

struct ThreadMemory {
    int field00[4];
    Heap* heap;
};

extern "C" {
ThreadMemory* GetThreadMemory();

void FreeBlock(void* block)
{
    if (block)
        GetThreadMemory()->heap->Free(block, 12);
}
}
