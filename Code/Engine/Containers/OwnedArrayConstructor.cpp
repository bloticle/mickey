// Construct an array of eight-byte elements with a fixed initial size.
struct AllocationHint { int kind; };
struct Element { int words[2]; };

struct ElementArray {
    Element* items;
    unsigned capacity;
    unsigned size;
};

extern "C" {
void* NiNewArray(unsigned bytes, const AllocationHint& hint);
void* fn_8000D334(void* storage, void (*construct)(void*), void (*destroy)(void*, int),
                  unsigned size, unsigned count);
void ConstructElement(void* element);

ElementArray* ConstructArray(ElementArray* array, unsigned capacity)
{
    if (capacity) {
        AllocationHint hint = { 0 };
        void* storage = NiNewArray(capacity * sizeof(Element) + 16, hint);
        array->items = (Element*)fn_8000D334(storage, ConstructElement, 0, sizeof(Element), capacity);
    } else {
        array->items = 0;
    }
    array->capacity = capacity;
    array->size = 0;
    return array;
}
}
