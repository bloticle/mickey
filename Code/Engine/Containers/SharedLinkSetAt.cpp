// Store a counted link in an indexed array and keep the number of non-null
// entries current.
#include "Containers/SharedLink.h"

struct SharedLinkArray {
    void* dispatch;
    SharedLink* data;
    unsigned short capacity;
    unsigned short size;
    unsigned short used;
    unsigned short growth;
};

// Null link used for comparisons. It has no destructor because the compiler
// would emit an extra copy of one, so the reference is dropped by hand.
struct NullLink {
    SharedObject* target;
    NullLink(SharedObject* object) : target(object)
    {
        if (target)
            target->AddReference();
    }
    void Drop()
    {
        if (target)
            target->Release();
    }
};

inline bool Differs(const SharedLink& link)
{
    NullLink null(0);
    bool differs = link.target != null.target;
    null.Drop();
    return differs;
}

inline bool Matches(const SharedLink& link)
{
    NullLink null(0);
    bool matches = link.target == null.target;
    null.Drop();
    return matches;
}

extern "C" void SetAt(SharedLinkArray* self, unsigned position, const SharedLink& value)
{
    unsigned short index = position;
    if (index >= self->size) {
        self->size = index + 1;
        if (Differs(value))
            ++self->used;
    } else if (Differs(value)) {
        if (Matches(self->data[index]))
            ++self->used;
    } else {
        if (Differs(self->data[index]))
            --self->used;
    }
    self->data[index] = value;
}
