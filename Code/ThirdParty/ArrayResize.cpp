// Change the length of a growable array of fixed-size elements. Storage shrinks once less
// than half is used and grows by a quarter beyond the requested length.
struct Element {
    char bytes[ELEMENT_SIZE];
};

struct Array {
    Element* data;
    unsigned size;
    unsigned capacity;
};

extern "C" {
void DestroyElements(Element* first, unsigned count);
void SetCapacity(Array* array, const void* heapAddress, unsigned capacity);

void ResizeArray(Array* array, const void* heapAddress, unsigned size)
{
    unsigned oldSize = array->size;
    if (size < oldSize) {
        DestroyElements(array->data + size, oldSize - size);
        if (size < array->capacity >> 1)
            SetCapacity(array, heapAddress, size);
    } else if (size >= array->capacity) {
        SetCapacity(array, heapAddress, size + (size >> 2));
    }
    array->size = size;
}
}
