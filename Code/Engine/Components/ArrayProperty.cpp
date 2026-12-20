// The name array owns references. Its inner resize loop is still a retail range.
#ifdef RANGE_NameCollectionAccess
#include "Components/ComponentProperties.h"
#define RANGE_NameCollection
#else
#include "Components/PropertyMetadata.h"
#endif

typedef SCALAR_TYPE Element;
typedef PropertyArray<Element> Items;
typedef ArrayValue<Element> Value;
typedef unsigned short Index;

struct ArrayDescriptor : PropertyDescriptor {
    void (*write)(ComponentProperties*, Value*, const Items*);
    const Items* (*read)(ComponentProperties*, Value*);
};

struct AllocationTag {
    unsigned id;
    AllocationTag() : id(0) {}
};
struct ArrayAllocator {
#ifdef RANGE_NameCollection
    unsigned char state;
    ArrayAllocator() : state(0) {}
#else
    ArrayAllocator() {}
#endif
};

extern "C" {
extern Name primitiveName;
Items* MutableItems(Value*);
const Items* GetItems(Value*);
Element* ReallocateItems(const ArrayAllocator&, Element*, unsigned, unsigned, const AllocationTag&);
Element* AllocateItems(const ArrayAllocator&, unsigned, const AllocationTag&);
void SetCount(Items*, int, const Element&);

#ifdef RANGE_NameCollection
void DefaultItem(Name*);
void DestroyName(Name*, int);
#elif defined(RANGE_Point3Collection)
extern const Element zeroPoint;
const Element& DefaultItem();
#elif defined(RANGE_FloatCollection)
extern const Element zeroFloat;
Element DefaultItem();
#else
Element DefaultItem();
#endif

#ifndef RANGE_NameCollectionAccess
void ResizeCollection(Value* self, int requested) {
#ifdef RANGE_NameCollection
    Name initial;
    DefaultItem(&initial);
    SetCount(MutableItems(self), requested, initial);
    DestroyName(&initial, -1);
#else
    const Element& initial = DefaultItem();
    SetCount(MutableItems(self), requested, initial);
#endif
}

#endif

#ifndef RANGE_NameCollection
// Double the capacity unless the request is larger or the index would overflow.
inline int Growth(Index capacity, Index requested) {
    if (capacity > 0x7fff)
        return 0xffff - capacity;
    return requested > Index(capacity * 2) ? requested - capacity : capacity;
}

inline void Grow(Items* items, Index extra) {
    Index next = items->capacity + extra;
    if (items->data)
        items->data = ReallocateItems(ArrayAllocator(), items->data, items->count, next, AllocationTag());
    else
        items->data = AllocateItems(ArrayAllocator(), next * sizeof(Element), AllocationTag());
    items->capacity = next;
}

inline void Reserve(Items* items, int requested) {
    Index current = items->capacity;
    if (requested > current) {
        int extra = Growth(current, requested);
        if (extra > 0)
            Grow(items, extra);
    }
}

inline void Fill(Element* first, int length, const Element& value) {
#ifdef RANGE_BoolCollection
    for (int i = 0; i < length; ++i)
        first[unsigned(i)] = value;
#else
    for (int i = 0; i < length; ++i)
        first[i] = value;
#endif
}

void SetCount(Items* items, int requested, const Element& initial) {
    Index size = requested;
    if (requested == items->count)
        return;
    Reserve(items, requested);
    if (size > items->count)
        Fill(items->data + items->count, size - items->count, initial);
    items->count = size;
}

#endif

#if !defined(RANGE_NameCollection) || defined(RANGE_NameCollectionAccess)
#ifdef RANGE_NameCollection
void ConstructItem(const ArrayAllocator&, Name* slot, Name* value) {
    if (slot) {
        RetainName(value);
        *slot = *value;
    }
}
#elif defined(RANGE_Point3Collection)
const Element& DefaultItem() { return zeroPoint; }
#elif defined(RANGE_FloatCollection)
Element DefaultItem() { return zeroFloat; }
#else
Element DefaultItem() { return 0; }
#endif

unsigned CollectionSize(Value* self) { return GetItems(self)->count; }
int IsArrayValue(Value*) { return 1; }
const Name* PrimitiveName(Value*) { return &primitiveName; }

void WriteCollection(Value* self, ComponentProperties* owner, const Items* input) {
    static_cast<ArrayDescriptor*>(self->Descriptor())->write(owner, self, input);
}

const Items* ReadCollection(Value* self, ComponentProperties* owner) {
    return static_cast<ArrayDescriptor*>(self->Descriptor())->read(owner, self);
}

PropertyDescriptor* GetDescriptor(Value* self) { return self->Descriptor(); }
#endif
}
