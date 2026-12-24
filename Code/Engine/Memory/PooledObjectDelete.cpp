// Deleting destructors of classes whose own destructor is empty and whose storage goes back
// to the heap owned by the memory router. The size is either fixed or kept in the object.
extern "C" {
struct Heap {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Free(void* storage, int size);
};
struct MemoryRouter {
    int unknown0[4];
    Heap* heap;
};
MemoryRouter* GetMemoryRouter();

#ifdef FIXED_SIZE
static inline void FreeObject(void* object)
{
    if (object != 0)
        GetMemoryRouter()->heap->Free(object, FIXED_SIZE);
}

void* DeleteObject(void* object, int release)
{
    if (object != 0 && release > 0)
        FreeObject(object);
    return object;
}
#endif

#ifdef STORED_SIZE
struct SizedObject {
    const void* dispatch;
    unsigned short size;
};

void* DeleteObject(SizedObject* object, int release)
{
    if (object != 0 && release > 0)
        GetMemoryRouter()->heap->Free(object, object->size);
    return object;
}
#endif

#ifdef FREE_WITH_HEAP
struct Destructible {
    virtual void Destroy(int release);
};
struct AllocatorView {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Free(void* storage);
};

bool DestroyAndFree(Destructible* object, AllocatorView* allocator)
{
    if (object != 0)
        object->Destroy(1);
    allocator->Free(object);
    return true;
}
#endif
}
