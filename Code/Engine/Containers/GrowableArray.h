#pragma once

// Array with 16-bit size and capacity. Growth doubles the capacity until it
// passes 0x7FFF. The reallocation helpers are separate retail functions.
#ifdef CLEARED_ALLOCATOR
struct ArrayAllocator {}; // Value-initialized, so its single byte is written.
#else
struct ArrayAllocator { ArrayAllocator() {} };
#endif
struct AllocationTag {
    unsigned id;
    AllocationTag() : id(0) {}
};

template <class T> struct GrowableArray;

extern "C" {
ARRAY_ELEMENT* ReallocateElements(const ArrayAllocator&, ARRAY_ELEMENT* old, unsigned used,
                                  unsigned capacity, const AllocationTag&);
ARRAY_ELEMENT* AllocateBytes(const ArrayAllocator&, unsigned bytes, const AllocationTag&);
}

template <class T>
struct GrowableArray {
    T* data;
    unsigned short size;
    unsigned short capacity;

    static int GrowthFor(unsigned short capacity, int needed)
    {
        if (capacity > 0x7FFF)
            return 0xFFFF - capacity;
        int extra = capacity;
        if ((unsigned short)needed > (unsigned short)(capacity * 2))
            extra = (unsigned short)needed - capacity;
        return extra;
    }

    void Grow(int extra)
    {
        if (extra > 0) {
            unsigned short next = capacity + (unsigned short)extra;
            if (data)
                data = ReallocateElements(ArrayAllocator(), data, size, next, AllocationTag());
            else
                data = AllocateBytes(ArrayAllocator(), next * sizeof(T), AllocationTag());
            capacity = next;
        }
    }

    void Reserve(int needed)
    {
        if (needed > capacity)
            Grow(GrowthFor(capacity, needed));
    }
};
