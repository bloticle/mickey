// Storage management for small vectors with 16-bit size and capacity.
// Element types are unknown; allocators are empty objects passed by address, as in retail.
struct Allocator {
    char state;
    Allocator() : state(0) {}
};

struct SmallVector {
    void* begin;
    unsigned short size;
    unsigned short capacity;
};

#ifdef DELETE_VECTOR
extern "C" {
void ClearElements(SmallVector* vector);
void FreeElements(Allocator* allocator, void* elements);
void DeleteObject(void* object);

SmallVector* DeleteVector(SmallVector* vector, int mode)
{
    if (vector) {
        if (vector->begin) {
            ClearElements(vector);
            Allocator allocator;
            FreeElements(&allocator, vector->begin);
            vector->begin = 0;
        }
        vector->capacity = 0;
        if (mode > 0)
            DeleteObject(vector);
    }
    return vector;
}
}
#endif

#ifdef SHRINK_VECTOR
struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};

extern "C" {
void* ReallocateElements(const Allocator& allocator, void* elements, unsigned oldCount, unsigned count, const AllocationHint& hint);
void FreeElements(const Allocator& allocator, void* elements);

void ShrinkToFit(SmallVector* vector)
{
    if (vector->size != vector->capacity && vector->begin) {
        if (vector->size) {
            vector->begin = ReallocateElements(Allocator(), vector->begin, vector->size, vector->size, AllocationHint());
        } else {
            FreeElements(Allocator(), vector->begin);
            vector->begin = 0;
        }
        vector->capacity = vector->size;
    }
}
}
#endif

