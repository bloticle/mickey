// Containers of the physics middleware that take storage from the memory router's heap.
extern "C" {
struct Heap {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Free(void* storage, int size);
    virtual void Unknown3();
    virtual void FreeArray(void* storage, int count, int elementSize);
};
struct MemoryRouter {
    int unknown0[4];
    Heap* heap;
};
MemoryRouter* GetMemoryRouter();

#ifdef CLEAR_ARRAY
struct HeapArray {
    void* data;
    int size;
    int capacityAndFlags; // the sign bit means the storage is not owned
};

void ClearAndFree(HeapArray* self)
{
    Heap* heap = GetMemoryRouter()->heap;
    self->size = 0;
    if ((self->capacityAndFlags & 0x80000000) == 0)
        heap->FreeArray(self->data, self->capacityAndFlags & 0x3fffffff, 4);
    self->data = 0;
    self->capacityAndFlags = 0x80000000;
}
#endif

#ifdef MULTI_MAP_INSERT
struct Entry {
    int value;
    int next;
};
struct PointerMap;
struct MultiMap {
    Entry* entries;
    int unknown4[2];
    char map[1];
};
int GetWithDefault(void* map, int key, int fallback);
int AllocateEntry(MultiMap* self);
void InsertKey(void* map, Heap* heap, int key, int value);

void InsertValue(MultiMap* self, int key, const int& value)
{
    int next = GetWithDefault(self->map, key, -1);
    int index = AllocateEntry(self);
    Entry& entry = self->entries[index];
    entry.value = value;
    entry.next = next;
    InsertKey(self->map, GetMemoryRouter()->heap, key, index);
}
#endif

#ifdef DESTROY_REFERENCE_HOLDER
struct Counted;
void RemoveReference(Counted* object);
extern const void* const HolderDispatch[];
struct ReferenceHolder {
    const void* const* dispatch;
    unsigned short size;
    unsigned short references;
    Counted* object;
};

void* DestroyHolder(ReferenceHolder* self, int release)
{
    if (self != 0) {
        self->dispatch = HolderDispatch;
        if (self->object != 0)
            RemoveReference(self->object);
        if (release > 0)
            GetMemoryRouter()->heap->Free(self, self->size);
    }
    return self;
}
#endif

}
