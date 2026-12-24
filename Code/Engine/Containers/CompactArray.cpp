// Growable arrays whose capacity follows their size. Shrinking below half of the
// capacity trims the storage, and growing reserves an extra quarter.
struct Element {
    unsigned words[3];
};
struct CompactArray {
    Element* data;
    unsigned size;
    unsigned capacity;
};

extern "C" {
void DestroyElements(Element* first, unsigned count);
void Reserve(CompactArray* array, const void* allocator, unsigned capacity);

#ifdef RESIZE
void ResizeWithoutConstruction(CompactArray* array, const void* allocator, unsigned size)
{
    if (size < array->size) {
        DestroyElements(array->data + size, array->size - size);
        if (size < array->capacity >> 1)
            Reserve(array, allocator, size);
    } else if (size >= array->capacity) {
        Reserve(array, allocator, size + (size >> 2));
    }
    array->size = size;
}
#endif

#ifdef POP
struct CountedArray {
    unsigned size;
};
void RemoveElement(CountedArray* array, unsigned index);

void PopElement(CountedArray* array)
{
    if (array->size) {
        RemoveElement(array, array->size - 1);
        --array->size;
    }
}
#endif
}
