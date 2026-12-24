// Deleting destructor of a growable array whose capacity word carries flag
// bits: the top bit marks storage the array does not own. ELEMENT_SIZE is the
// size of one element; the element types are unidentified.
class Heap {
public:
    virtual void Destroy(int deleting);
    virtual void* AllocateBlock(int bytes);
    virtual void FreeBlock(void* memory, int bytes);
    virtual void* AllocateBuffer(int count, int size);
    virtual void FreeBuffer(void* memory, int count, int size);
};

struct MemoryRouter {
    int words[4];
    Heap* heap;
};

extern "C" MemoryRouter* GetMemoryRouter();

struct FlaggedArray {
    void* data;
    int size;
    int capacityAndFlags;

    int Capacity() const { return capacityAndFlags & 0x3FFFFFFF; }
};

extern "C" FlaggedArray* DestroyArray(FlaggedArray* self, short deleting)
{
    if (self) {
        Heap* heap = GetMemoryRouter()->heap;
        self->size = 0;
        if ((self->capacityAndFlags & 0x80000000) == 0)
            heap->FreeBuffer(self->data, self->Capacity(), ELEMENT_SIZE);
        self->data = 0;
        self->capacityAndFlags = 0x80000000;
        if (deleting > 0 && self)
            GetMemoryRouter()->heap->FreeBlock(self, sizeof(FlaggedArray));
    }
    return self;
}
