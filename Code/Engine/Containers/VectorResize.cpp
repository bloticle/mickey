// Resizing helpers of a growable array {data, size, capacity}.
// One template instance per element type; element types are unknown.
#ifdef ELEMENT_WORDS
struct Element { int words[ELEMENT_WORDS]; };
#define ELEMENT Element
#endif

struct Vector {
    ELEMENT* data;
    unsigned size;
    unsigned capacity;
};

extern "C" {
void ConstructRange(ELEMENT* first, unsigned count);
void DestroyRange(ELEMENT* first, unsigned count);
void Reallocate(Vector* vector, void* allocator, unsigned capacity);
void ChangeSize(Vector* vector, void* allocator, unsigned size);

#ifdef RESIZE_CONSTRUCT
void Resize(Vector* vector, unsigned size)
{
    unsigned previous = vector->size;
    ChangeSize(vector, vector, size);
    if (size > previous)
        ConstructRange(vector->data + previous, size - previous);
}
#endif

#ifdef CHANGE_SIZE
void ChangeSize(Vector* vector, void* allocator, unsigned size)
{
    if (size < vector->size) {
        DestroyRange(vector->data + size, vector->size - size);
        if (size < vector->capacity >> 1)
            Reallocate(vector, allocator, size);
    } else if (size >= vector->capacity) {
        Reallocate(vector, allocator, size + (size >> 2));
    }
    vector->size = size;
}
#endif
}
