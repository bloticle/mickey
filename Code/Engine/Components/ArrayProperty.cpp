// The name array owns references. Its inner resize loop is still a retail range.
#include "Components/ComponentProperties.h"
#if defined(RANGE_NameCollectionAccess) || defined(RANGE_NameCollectionInit) || defined(RANGE_NameCollectionStorage) || defined(RANGE_NameCollectionDefault)
#define RANGE_NameCollection
#endif

typedef SCALAR_TYPE Element;
typedef PropertyArray<Element> Items;
typedef ArrayValue<Element> Value;
typedef unsigned short Index;

struct ArrayDescriptor : PropertyDescriptor {
    void (*write)(ComponentProperties*, Value*, const Items*);
    const Items* (*read)(ComponentProperties*, Value*);
    void (*writeElement)(ComponentProperties*, Value*, const Element*, unsigned);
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

#ifdef RANGE_NameCollectionElement
Name* NameAt(Items*, unsigned);
void SetName(Name*, const Name*);

void InitElement(Value* self, const Name* input, unsigned index) {
    SetName(NameAt(MutableItems(self), index), input);
}
#elif defined(InitElement)
void InitElement(Value* self, const Element* input, unsigned index) {
    Items* items = MutableItems(self);
    items->data[Index(index)] = *input;
}
#endif

#ifdef InitScalar
void InitScalar(Value*, const void*) {}
#endif
}

#ifdef ExternalAsset
#include "Components/PropertyMetadata.h"
#endif

extern "C" {
#ifdef ResizeCollection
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

#if defined(ResizeCollection) && !defined(RANGE_NameCollection)
// Double the capacity unless the request is larger or the index would overflow.
inline int Growth(Index capacity, Index requested) {
    if (capacity > 0x7fff)
        return 0xffff - capacity;
    return requested > Index(capacity * 2) ? requested - capacity : capacity;
}

#endif

inline void Grow(Items* items, Index extra) {
    Index next = items->capacity + extra;
    if (items->data)
        items->data = ReallocateItems(ArrayAllocator(), items->data, items->count, next, AllocationTag());
    else
        items->data = AllocateItems(ArrayAllocator(), next * sizeof(Element), AllocationTag());
    items->capacity = next;
}

#if defined(ResizeCollection) && !defined(RANGE_NameCollection)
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

#ifdef CollectionSize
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

#if defined(CloneCollection) || defined(InitCollection) || defined(ReadArrayDefault)
extern const char collectionDispatch[];
extern Items defaultItems;
Items* AssignItems(Items*, const Items*);

#ifdef RANGE_NameCollection
void SetExactCount(Items*, Index);
void CopyItem(const ArrayAllocator&, Name*, const Name*);
#endif
void FreeItems(const ArrayAllocator&, Element*);

inline void Compact(Items* items) {
    if (items->count != items->capacity && items->data) {
        if (items->count)
            items->data = ReallocateItems(ArrayAllocator(), items->data, items->count, items->count, AllocationTag());
        else {
            FreeItems(ArrayAllocator(), items->data);
            items->data = 0;
        }
        items->capacity = items->count;
    }
}

#ifndef RANGE_NameCollection
// Cloning allocates only as many slots as the source currently uses.
inline void SetExactCount(Items* items, Index size) {
    if (size > items->count && size > items->capacity) {
        int extra = size - items->capacity;
        if (extra > 0)
            Grow(items, extra);
    }
    items->count = size;
    Compact(items);
}
#endif

inline void CopyItems(Items* dest, const Items* source) {
    SetExactCount(dest, source->count);
    for (Index i = 0; i < dest->count; ++i) {
#ifdef RANGE_NameCollection
        CopyItem(ArrayAllocator(), &dest->data[i], &source->data[i]);
#else
        dest->data[i] = source->data[i];
#endif
    }
}

#if defined(InitCollection) && !defined(RANGE_Point3CollectionInit)
Items* MutableItems(Value* self) { return &self->items; }
#endif

#ifdef CloneCollection
Value* CloneCollection(Value* self) {
    Value* copy = static_cast<Value*>(self->Descriptor()->CreateValue());
    CopyItems(&copy->items, &self->items);
    return copy;
}

#endif
#endif

#ifdef WriteElement
void WriteElement(Value* self, ComponentProperties* owner, const Element* input, unsigned index) {
    ArrayDescriptor* descriptor = static_cast<ArrayDescriptor*>(self->Descriptor());
    descriptor->writeElement(owner, self, input, index);
}
#endif

#ifdef InitCollection
void InitCollection(Value* self, const Items* source) {
    CopyItems(&self->items, source);
}
#ifdef RANGE_NameCollection
void CopyItem(const ArrayAllocator&, Name* slot, const Name* source) {
    CopyInternedName(slot, *source);
}
#endif
#endif

#ifdef CloneCollection
struct CollectionStorage {
    const void* dispatch;
    Items items;
};

CollectionStorage* InitializeCollection(CollectionStorage* self) {
    self->dispatch = collectionDispatch;
    self->items.data = 0;
    self->items.count = 0;
    self->items.capacity = 0;
    AssignItems(&self->items, &defaultItems);
    return self;
}

#ifndef RANGE_NameCollection
Items* AssignItems(Items* dest, const Items* source) {
    SetExactCount(dest, source->count);
    for (Index i = 0; i < dest->count; ++i)
        dest->data[i] = source->data[i];
    return dest;
}
#endif
#endif

#ifdef RANGE_NameCollectionStorage
void FreeItems(const ArrayAllocator&, Element*);

void CompactNames(Items* items) {
    if (items->count != items->capacity && items->data) {
        if (items->count)
            items->data = ReallocateItems(ArrayAllocator(), items->data, items->count, items->count, AllocationTag());
        else {
            FreeItems(ArrayAllocator(), items->data);
            items->data = 0;
        }
        items->capacity = items->count;
    }
}

void GrowNames(Items* items, int extra) {
    if (extra <= 0)
        return;
    Index next = items->capacity + Index(extra);
    if (items->data)
        items->data = ReallocateItems(ArrayAllocator(), items->data, items->count, next, AllocationTag());
    else
        items->data = AllocateItems(ArrayAllocator(), next * sizeof(Element), AllocationTag());
    items->capacity = next;
}
#endif

#ifdef ReadArrayDefault
void ReadArrayDefault(PropertyDescriptor*, Items* out) {
    CopyItems(out, &defaultItems);
}
#endif
}
