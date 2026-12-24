// Growable pointer arrays with a dispatch table and 16-bit counters: construction, deletion and
// growth on assignment. The element classes are not known yet, so only the shared layout is named.
// The dispatch table is bound explicitly because each retail class has its own label.
#include "ReferenceCount.h"

struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};

extern "C" {
void* AllocateElements(unsigned bytes, const AllocationHint& hint);
void FreeElements(void* elements);
void NiDeleteObject(void* object, unsigned bytes);
}

class CountedObject {
public:
    virtual ~CountedObject();
    virtual void DeleteThis();
    unsigned references;

    void Retain() { IncrementReference(references); }
    void Release() {
        if (DecrementReference(references) == 0)
            DeleteThis();
    }
};

template <class T>
struct ObjectArray {
    const void* dispatch;
    T* elements;
    unsigned short capacity;
    unsigned short end;
    unsigned short used;
    unsigned short growth;
};

#ifdef CONSTRUCT_ARRAY
extern "C" const char ArrayDispatch[];

inline void Resize(ObjectArray<void*>* array, unsigned requested)
{
    unsigned short capacity = requested;
    unsigned short i;
    if (capacity == array->capacity)
        return;
    if (capacity < array->end) {
        for (i = capacity; i < array->end; i++) {
            if (array->elements[i]) {
                array->elements[i] = 0;
                array->used--;
            }
        }
        array->end = capacity;
    }
    array->capacity = capacity;
    void** old = array->elements;
    if (array->capacity > 0) {
        array->elements = (void**)AllocateElements(array->capacity * sizeof(void*), AllocationHint());
        for (i = 0; i < array->end; i++)
            array->elements[i] = old[i];
        for (i = array->end; i < array->capacity; i++)
            array->elements[i] = 0;
    } else {
        array->elements = 0;
    }
    FreeElements(old);
}

extern "C" ObjectArray<void*>* ConstructArray(ObjectArray<void*>* array, unsigned capacity, unsigned short growth)
{
    array->dispatch = ArrayDispatch;
    array->elements = 0;
    array->capacity = 0;
    array->end = 0;
    array->used = 0;
    array->growth = growth;
    Resize(array, capacity);
    return array;
}
#endif

#if defined(DELETE_ARRAY) || defined(DELETE_DERIVED_ARRAY)
extern "C" const char ArrayDispatch[];

inline void DestroyArray(ObjectArray<void*>* array)
{
    array->dispatch = ArrayDispatch;
    FreeElements(array->elements);
}

extern "C" ObjectArray<void*>* DeleteArray(ObjectArray<void*>* array, int mode)
{
    if (array) {
#ifdef DELETE_DERIVED_ARRAY
        // The derived class adds nothing, but its inlined base destructor tests the pointer again.
        if (array)
#endif
            DestroyArray(array);
        if (mode > 0)
            NiDeleteObject(array, 16);
    }
    return array;
}
#endif

#ifdef DELETE_REFERENCE
struct Reference {
    CountedObject* object;
};

extern "C" Reference* DeleteReference(Reference* reference, int mode)
{
    if (reference) {
        CountedObject* object = reference->object;
        if (object)
            object->Release();
        if (mode > 0)
            NiDeleteObject(reference, sizeof(Reference));
    }
    return reference;
}
#endif

#ifdef SET_AT_GROW
struct ObjectRef {
    CountedObject* object;

    void Assign(const ObjectRef& other) {
        if (object != other.object) {
            if (object)
                object->Release();
            object = other.object;
            if (object)
                object->Retain();
        }
    }
};

// A temporary reference. It is closed by hand so that no out-of-line destructor is emitted here.
struct TemporaryRef {
    CountedObject* object;

    TemporaryRef(CountedObject* target) : object(target) {
        if (object)
            object->Retain();
    }
    void Close() const {
        if (object)
            object->Release();
    }
    const ObjectRef& AsRef() const { return reinterpret_cast<const ObjectRef&>(*this); }
};

struct Comparison {
    bool value;
    Comparison(bool result) : value(result) {}
    operator bool() const { return value; }
};

// Each comparison builds an empty temporary, which keeps the result as a value before the branch.
inline Comparison IsEmpty(const ObjectRef& reference)
{
    const TemporaryRef empty(0);
    return reference.object == empty.object;
}

inline Comparison IsSet(const ObjectRef& reference)
{
    const TemporaryRef empty(0);
    return reference.object != empty.object;
}

extern "C" {
void* NiNewArray(unsigned bytes, const AllocationHint& hint);
void NiDeleteArray(void* memory);
ObjectRef* ConstructReference(ObjectRef* reference, int mode);
ObjectRef* DestroyReference(ObjectRef* reference, int mode);
typedef ObjectRef* (*ReferenceStep)(ObjectRef*, int);
void* ConstructNewArray(void* block, ReferenceStep construct, ReferenceStep destroy, unsigned size, unsigned count);
void DestroyNewArray(void* elements, ReferenceStep destroy, void (*release)(void*), int sized);
}

inline void Resize(ObjectArray<ObjectRef>* array, unsigned requested)
{
    unsigned short capacity = requested;
    unsigned short i;
    if (capacity == array->capacity)
        return;
    if (capacity < array->end) {
        for (i = capacity; i < array->end; i++) {
            if (IsSet(array->elements[i])) {
                const TemporaryRef empty(0);
                array->elements[i].Assign(empty.AsRef());
                empty.Close();
                array->used--;
            }
        }
        array->end = capacity;
    }
    array->capacity = capacity;
    ObjectRef* old = array->elements;
    if (array->capacity > 0) {
        array->elements = (ObjectRef*)ConstructNewArray(
            NiNewArray(array->capacity * sizeof(ObjectRef) + 16, AllocationHint()),
            ConstructReference, DestroyReference, sizeof(ObjectRef), array->capacity);
        for (i = 0; i < array->end; i++)
            array->elements[i].Assign(old[i]);
        for (i = array->end; i < array->capacity; i++) {
            const TemporaryRef empty(0);
            array->elements[i].Assign(empty.AsRef());
            empty.Close();
        }
    } else {
        array->elements = 0;
    }
    DestroyNewArray(old, DestroyReference, NiDeleteArray, 1);
}

extern "C" unsigned SetAtGrow(ObjectArray<ObjectRef>* array, unsigned position, const ObjectRef& value)
{
    unsigned short index = position;
    if (index >= array->capacity)
        Resize(array, index + array->growth);
    if (index >= array->end) {
        array->end = index + 1;
        if (IsSet(value))
            array->used++;
    } else if (IsSet(value)) {
        if (IsEmpty(array->elements[index]))
            array->used++;
    } else if (IsSet(array->elements[index])) {
        array->used--;
    }
    array->elements[index].Assign(value);
    return index;
}
#endif
