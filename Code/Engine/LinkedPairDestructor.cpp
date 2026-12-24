// Deleting destructor of an object with two counted links on top of a shared
// base. The object records its own size for the block allocator.
#include "Containers/SharedLink.h"

class Heap {
public:
    virtual void Destroy(int deleting);
    virtual void* AllocateBlock(int bytes);
    virtual void FreeBlock(void* memory, int bytes);
};

struct MemoryRouter {
    int words[4];
    Heap* heap;
};

struct LinkedPair {
    void* dispatch;
    unsigned short size;
    char base[0xE];
    SharedObject* first;
    SharedObject* second;
};

extern "C" {
MemoryRouter* GetMemoryRouter();
void DestroyBase(LinkedPair* self, int deleting);
}

inline void Release(SharedObject** link)
{
    if (link) {
        if (*link)
            (*link)->Release();
    }
}

extern "C" LinkedPair* DestroyPair(LinkedPair* self, short deleting)
{
    if (self) {
        Release(&self->second);
        Release(&self->first);
        if (self)
            DestroyBase(self, 0);
        if (deleting > 0)
            GetMemoryRouter()->heap->FreeBlock(self, self->size);
    }
    return self;
}
