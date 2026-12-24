// Put a pointer in the first empty slot of a growable array, extending the array when it is
// full. Returns the slot index, or -1 when asked to store null.
struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};

extern "C" {
void* fn_80500264(unsigned bytes, const AllocationHint& hint);
void fn_805005C4(void* storage);
}

struct PointerArray {
    const void* dispatch;
    void** elements;
    unsigned short capacity;
    unsigned short end;
    unsigned short used;
    unsigned short growth;
};

inline void Resize(PointerArray* array, unsigned requested)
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
        array->elements = (void**)fn_80500264(array->capacity * sizeof(void*), AllocationHint());
        for (i = 0; i < array->end; i++)
            array->elements[i] = old[i];
        for (i = array->end; i < array->capacity; i++)
            array->elements[i] = 0;
    } else {
        array->elements = 0;
    }
    fn_805005C4(old);
}

inline unsigned SetAtGrow(PointerArray* array, unsigned position, void* const& value)
{
    unsigned short index = position;
    if (index >= array->capacity)
        Resize(array, index + array->growth);
    if (index >= array->end) {
        array->end = index + 1;
        if (value)
            array->used++;
    } else if (value) {
        if (!array->elements[index])
            array->used++;
    } else if (array->elements[index]) {
        array->used--;
    }
    array->elements[index] = value;
    return index;
}

extern "C" int AddFirstEmpty(PointerArray* array, void* const& value)
{
    if (!value)
        return -1;
    unsigned short end = array->end;
    for (unsigned short i = 0; i < end; i++) {
        if (!array->elements[i]) {
            array->elements[i] = value;
            array->used++;
            return i;
        }
    }
    return SetAtGrow(array, end, value);
}
