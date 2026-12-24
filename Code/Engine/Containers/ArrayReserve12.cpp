// Grow an array of 12-byte elements with 16-bit counts to a requested size.
typedef unsigned short Index;

struct Element {
    unsigned words[3];
};

struct Tag {
    unsigned id;
    Tag() : id(0) {}
};
struct Allocator {
    char state;
    Allocator() : state(0) {}
};

extern "C" {
Element* Resize(const Allocator&, Element*, unsigned count, unsigned capacity, const Tag&);
Element* Allocate(const Allocator&, unsigned bytes, const Tag&);
}

struct Array {
    Element* data;
    Index count;
    Index capacity;

    static int Growth(Index capacity, Index requested)
    {
        // Stop doubling once the next capacity would overflow an Index.
        if (capacity > 0x7FFF)
            return 0xFFFF - capacity;
        return requested > Index(capacity * 2) ? requested - capacity : capacity;
    }

    void Grow(Index extra)
    {
        Index next = capacity + extra;
        if (data)
            data = Resize(Allocator(), data, count, next, Tag());
        else
            data = Allocate(Allocator(), next * sizeof(Element), Tag());
        capacity = next;
    }
};

extern "C" void Reserve(Array* self, int requested)
{
    Index current = self->capacity;
    if (requested > current) {
        int extra = Array::Growth(current, requested);
        if (extra > 0)
            self->Grow(extra);
    }
}
