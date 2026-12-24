// Storage management for arrays of reference-counted links: a compact set
// with 32-bit counts and an indexed array with 16-bit counts. The array
// construction helpers belong to the compiler runtime and are called by name
// because their retail symbols are still unnamed.
#include "Containers/SharedLink.h"

typedef void* (*Constructor)(void*, int);
typedef void (*Destructor)(void*, int);
typedef void (*Deallocator)(void*);

extern "C" {
void* NiNewArray(unsigned bytes, const unsigned& tag);
void NiDeleteArray(void*);
void NiDeleteObject(void*, unsigned bytes);
void* ConstructArray(void* memory, Constructor, Destructor, unsigned size, unsigned count);
void DestroyArray(void* data, Destructor, Deallocator, int hasHeader);
void* ConstructLink(void*, int);
void DestroyLink(void*, int);
}

inline SharedLink* NewLinks(unsigned count)
{
    unsigned tag = 0;
    return (SharedLink*)ConstructArray(NiNewArray(count * sizeof(SharedLink) + 16, tag), ConstructLink, DestroyLink,
                                       sizeof(SharedLink), count);
}

inline void DeleteLinks(SharedLink* links) { DestroyArray(links, DestroyLink, NiDeleteArray, 1); }

// Counted temporary without a destructor, because the compiler would emit an
// extra copy of one. Callers drop the reference themselves.
struct TemporaryLink {
    SharedObject* target;
    TemporaryLink(SharedObject* object) : target(object)
    {
        if (target)
            target->AddReference();
    }
    void Drop() const
    {
        if (target)
            target->Release();
    }
};

// Keeps the outcome of a comparison as a value before it is tested.
struct Comparison {
    bool value;
    Comparison(bool result) : value(result) {}
    operator bool() const { return value; }
};

inline Comparison IsSet(const SharedLink& link)
{
    const TemporaryLink none(0);
    return link.target != none.target;
}

struct SharedLinkSet {
    SharedLink* data;
    unsigned capacity;
    unsigned count;

    void RemoveAll()
    {
        for (unsigned i = 0; i < count; ++i)
            data[i] = 0;
        count = 0;
    }
};

struct SharedLinkArray {
    void* dispatch;
    SharedLink* data;
    unsigned short capacity;
    unsigned short size;
    unsigned short used;
    unsigned short growth;
};

extern "C" {
#if defined(SET_DESTROY)
SharedLinkSet* DestroySet(SharedLinkSet* self, short deleting)
{
    if (self) {
        self->RemoveAll();
        if (self)
            DeleteLinks(self->data);
        if (deleting > 0)
            NiDeleteObject(self, sizeof(SharedLinkSet));
    }
    return self;
}
#elif defined(SET_RESIZE)
void ResizeSet(SharedLinkSet* self, unsigned capacity)
{
    if (capacity < self->count)
        capacity = self->count;
    if (capacity != self->capacity) {
        SharedLink* links;
        if (capacity) {
            links = NewLinks(capacity);
            for (unsigned i = 0; i < self->count; ++i)
                links[i] = self->data[i];
        } else {
            links = 0;
        }
        DeleteLinks(self->data);
        self->data = links;
        self->capacity = capacity;
    }
}
#elif defined(ARRAY_RESIZE)
void ResizeArray(SharedLinkArray* self, unsigned requested)
{
    unsigned short capacity = requested;
    unsigned short i;
    if (capacity == self->capacity)
        return;
    if (capacity < self->size) {
        for (i = capacity; i < self->size; ++i) {
            if (IsSet(self->data[i])) {
                const TemporaryLink none(0);
                self->data[i] = (const SharedLink&)none;
                none.Drop();
                --self->used;
            }
        }
        self->size = capacity;
    }
    self->capacity = capacity;
    SharedLink* old = self->data;
    if (self->capacity > 0) {
        unsigned tag = 0;
        void* memory = NiNewArray(self->capacity * sizeof(SharedLink) + 16, tag);
        self->data = (SharedLink*)ConstructArray(memory, ConstructLink, DestroyLink, sizeof(SharedLink), capacity);
        for (i = 0; i < self->size; ++i)
            self->data[i] = old[i];
        for (i = self->size; i < self->capacity; ++i) {
            const TemporaryLink none(0);
            self->data[i] = (const SharedLink&)none;
            none.Drop();
        }
    } else {
        self->data = 0;
    }
    DeleteLinks(old);
}
#endif
}
