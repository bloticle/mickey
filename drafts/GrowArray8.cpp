// Grow a uint16-counted array of 8-byte elements to at least newCount,
// doubling capacity up to 0xFFFF, and set count = newCount.

extern "C" {
struct Allocator {
    unsigned char empty;
    Allocator() : empty(0) {}
};

struct Align {
    unsigned int value;
    Align() : value(0) {}
};

void* ReallocArray(const Allocator& alloc, void* data, unsigned int oldCount,
                   unsigned int newCap, const Align& align);
void* AllocArray(const Allocator& alloc, unsigned int bytes, const Align& align);

struct Array8 {
    void* data;
    unsigned short count;
    unsigned short capacity;
};

unsigned short GrowArray8(Array8* self, int newCount)
{
    unsigned short cap = self->capacity;
    if (newCount > cap) {
        int grow;
        if (cap > 0x7FFF) {
            grow = 0xFFFF - cap;
        } else {
            unsigned short req = static_cast<unsigned short>(newCount);
            unsigned short dbl = static_cast<unsigned short>(cap * 2);
            grow = (req > dbl) ? (req - cap) : cap;
        }
        if (grow > 0) {
            unsigned short newCap = static_cast<unsigned short>(cap + static_cast<unsigned short>(grow));
            if (self->data != 0) {
                Allocator alloc;
                Align align;
                self->data = ReallocArray(alloc, self->data, self->count, newCap, align);
            } else {
                Allocator alloc;
                Align align;
                self->data = AllocArray(alloc, static_cast<unsigned int>(newCap) << 3, align);
            }
            self->capacity = newCap;
        }
    }
    unsigned short req = static_cast<unsigned short>(newCount);
    unsigned short old = self->count;
    self->count = req;
    if (req < old) {
        return req;
    }
    return req;
}
}
