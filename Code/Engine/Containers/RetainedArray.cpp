// Construct a growable array of reference-counted pointers and give it an
// initial capacity. One template instance per retained type; type names are unknown.
#include "Containers/RetainedPointer.h"

struct ArrayHint { int kind; };

extern "C" {
extern const void* const ArrayDispatch[];
void* NiNewArray(unsigned bytes, const ArrayHint& hint);
void NiDeleteArray(void* storage);
void ConstructElement(void* element);
void DestroyElement(void* element, int release);
void* fn_8000D334(void* storage, void (*construct)(void*), void (*destroy)(void*, int),
                  unsigned size, unsigned count);
void fn_8000D664(void* elements, void (*destroy)(void*, int), void (*release)(void*), int flag);
}

// A counted temporary, released by hand so that no out-of-line destructor is emitted here.
struct TemporaryPointer {
    RetainedObject* object;

    TemporaryPointer(RetainedObject* target) : object(target)
    {
        if (object)
            object->Retain();
    }
    void Close() const
    {
        if (object)
            object->Release();
    }
    const RetainedPointer& AsPointer() const { return reinterpret_cast<const RetainedPointer&>(*this); }
};

// Keeps the outcome of a comparison as a value before it is tested.
struct Comparison {
    bool value;
    Comparison(bool result) : value(result) {}
    operator bool() const { return value; }
};

inline Comparison IsSet(const RetainedPointer& pointer)
{
    const TemporaryPointer empty(0);
    return pointer.object != empty.object;
}

struct RetainedArray {
    const void* dispatch;
    RetainedPointer* items;
    unsigned short capacity;
    unsigned short used;
    unsigned short occupied;
    unsigned short growth;

    void SetCapacity(unsigned requested);
};

inline void RetainedArray::SetCapacity(unsigned requested)
{
    unsigned short size = requested;
    unsigned short i;
    if (size == capacity)
        return;
    if (size < used) {
        for (i = size; i < used; i++) {
            if (IsSet(items[i])) {
                const TemporaryPointer empty(0);
                items[i] = empty.AsPointer();
                empty.Close();
                occupied--;
            }
        }
        used = size;
    }
    capacity = size;
    RetainedPointer* old = items;
    if (capacity > 0) {
        ArrayHint hint = { 0 };
        void* storage = NiNewArray(capacity * sizeof(RetainedPointer) + 16, hint);
        items = (RetainedPointer*)fn_8000D334(storage, ConstructElement, DestroyElement,
                                              sizeof(RetainedPointer), size);
        for (i = 0; i < used; i++)
            items[i] = old[i];
        for (i = used; i < capacity; i++) {
            const TemporaryPointer empty(0);
            items[i] = empty.AsPointer();
            empty.Close();
        }
    } else {
        items = 0;
    }
    fn_8000D664(old, DestroyElement, NiDeleteArray, 1);
}

extern "C" RetainedArray* ConstructArray(RetainedArray* self, unsigned size, unsigned short growth)
{
    self->dispatch = ArrayDispatch;
    self->items = 0;
    self->capacity = 0;
    self->used = 0;
    self->occupied = 0;
    self->growth = growth;
    self->SetCapacity(size);
    return self;
}
