// Wii array specializations with four-byte elements and 16-bit indices.
// Word represents storage only. The element types are still unidentified.
typedef unsigned short Index;
typedef unsigned Word;

struct Tag {
    unsigned id;
    Tag() : id(0) {}
};
struct Allocator { Allocator() {} };
extern "C" Word* Resize(const Allocator&, Word*, unsigned, unsigned, const Tag&);
extern "C" Word* Allocate(const Allocator&, unsigned, const Tag&);

#ifdef ARRAY_INSERT
struct Array {
    Word* data;
    Index count;
    Index capacity;

    static int Growth(Index capacity, Index requested) {
        // Stop doubling once the next capacity would overflow an Index.
        if (capacity > 0x7FFF)
            return 0xFFFF - capacity;
        return requested > Index(capacity * 2) ? requested - capacity : capacity;
    }

    void Grow(Index extra) {
        Index next = capacity + extra;
        if (data)
            data = Resize(Allocator(), data, count, next, Tag());
        else
            data = Allocate(Allocator(), next * sizeof(Word), Tag());
        capacity = next;
    }

    void Reserve(int requested) {
        Index current = capacity;
        if (requested > current) {
            int extra = Growth(current, requested);
            if (extra > 0)
                Grow(extra);
        }
    }

    void SetCount(int requested) {
        Reserve(requested);
        count = requested;
    }
};

extern "C" void Insert(Array* self, unsigned position, const Word& value) {
    Index index = position;
    Index last = self->count;
    self->SetCount(self->count + 1);
    for (Index i = last; i > index; --i)
        self->data[i] = self->data[i - 1];
    self->data[index] = value;
}

#else
extern "C" Word* ResizeBytes(Word*, unsigned, const Tag&);
extern "C" Word* AllocateBytes(unsigned, const Tag&);
extern "C" void ReleaseBytes(Word*);

// The allocator forwards a private copy of the allocation tag.
inline Word* ResizeStorage(Word* data, unsigned capacity, const Tag& tag) {
    Tag copy = tag;
    return ResizeBytes(data, capacity * sizeof(Word), copy);
}

inline Word* NewStorage(unsigned bytes, const Tag& tag) {
    Tag copy = tag;
    return AllocateBytes(bytes, copy);
}

// Each row in the layout binds one specialization to its retail symbol.
#define ARRAY_RESIZE(method) \
    Word* method(const Allocator&, Word* data, unsigned, unsigned capacity, const Tag& tag) { \
        return ResizeStorage(data, capacity, tag); \
    }
#define ARRAY_ALLOCATE(method) \
    Word* method(const Allocator&, unsigned bytes, const Tag& tag) { \
        return NewStorage(bytes, tag); \
    }
#define ARRAY_FREE(method) \
    void method(const Allocator&, Word* data) { ReleaseBytes(data); }

extern "C" {
#include "ArrayAllocators.h"
}
#endif
