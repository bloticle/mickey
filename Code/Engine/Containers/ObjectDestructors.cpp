// Deleting destructors of counted objects: members first, then the shared base, which lowers a global object count.
// The base table and count are shared by many classes. Member meanings come only from the calls made on them.
#include "Name.h"
#include "ReferenceCount.h"

extern "C" {
void NiDeleteObject(void* object, unsigned int size);
void FreeMemory(void* memory);
extern const char baseVtable[];
extern unsigned int liveObjects;
}

struct NameMember {
    Name name;

    ~NameMember() { ReleaseName(&name); }
};

struct BufferMember {
    void* memory;

    ~BufferMember() { FreeMemory(memory); }
};

struct Object {
    const void* vtable;
    unsigned int references;
#ifdef BUFFER_AND_NAME
    BufferMember buffer;
    int unknown0C[4];
    NameMember name;
#else
    int unknown08[3];
#endif
};

static inline void DestroyBase(Object* self)
{
    if (self) {
        self->vtable = baseVtable;
        DecrementReference(liveObjects);
    }
}

extern "C" Object* DestroyObject(Object* self, int deleteFlag)
{
    if (self) {
#ifdef BUFFER_AND_NAME
        self->name.~NameMember();
        self->buffer.~BufferMember();
#endif
        DestroyBase(self);
        if (deleteFlag > 0)
            NiDeleteObject(self, sizeof(Object));
    }
    return self;
}
