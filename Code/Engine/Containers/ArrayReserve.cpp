// Grow a 16-bit counted array of pointers to hold a requested number of elements.
// Capacity doubles until doubling would overflow the index type.
typedef unsigned short Index;

struct Allocator {};
struct AllocationTag {
    unsigned value;
    AllocationTag() : value(0) {}
};

extern "C" {
void** ResizeStorage(const Allocator& allocator, void** data, unsigned count, unsigned capacity, const AllocationTag& tag);
void** AllocateStorage(const Allocator& allocator, unsigned bytes, const AllocationTag& tag);
}

struct Array {
    void** data;
    Index count;
    Index capacity;

    static int Growth(Index capacity, Index requested)
    {
        if (capacity > 0x7FFF)
            return 0xFFFF - capacity;
        return requested > Index(capacity * 2) ? requested - capacity : capacity;
    }

    void Grow(Index extra)
    {
        Index next = capacity + extra;
        if (data)
            data = ResizeStorage(Allocator(), data, count, next, AllocationTag());
        else
            data = AllocateStorage(Allocator(), next * sizeof(void*), AllocationTag());
        capacity = next;
    }
};

extern "C" void ReserveArray(Array* array, int requested)
{
    Index current = array->capacity;
    if (requested > current) {
        int extra = Array::Growth(current, requested);
        if (extra > 0)
            array->Grow(extra);
    }
}
