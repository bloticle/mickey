// Destroy every element of a 16-bit counted array and return its storage to the allocator.
// The element types are not identified; each instance has its own destroy and free helpers.
typedef unsigned short Index;

struct Allocator {};

struct Array {
    void* data;
    Index count;
    Index capacity;
};

extern "C" {
void DestroyElements(const Allocator& allocator, void* data, int count);
void FreeStorage(const Allocator& allocator, void* data);

inline void DestroyAll(Array* array)
{
    DestroyElements(Allocator(), array->data, array->count);
    array->count = 0;
}

void ResetArray(Array* array)
{
    if (array->data) {
        DestroyAll(array);
        FreeStorage(Allocator(), array->data);
        array->data = 0;
    }
    array->capacity = 0;
}
}
