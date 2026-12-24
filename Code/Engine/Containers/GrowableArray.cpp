// Growable array of 4-byte elements with 16-bit counts, allocated through a stateless allocator.
extern "C" {
struct Allocator {
    Allocator() {}
};
struct AllocationFlags {
    unsigned value;
    AllocationFlags(unsigned flags) : value(flags) {}
};
struct GrowableArray {
    void* items;
    unsigned short size;
    unsigned short capacity;
};

void* ReallocateItems(const Allocator& allocator, void* items, unsigned oldSize, unsigned count,
                      const AllocationFlags& flags);
void* AllocateItems(const Allocator& allocator, unsigned bytes, const AllocationFlags& flags);
void FreeItems(Allocator* allocator, void* items);
void DeleteStorage(void* storage);

#ifdef SET_SIZE
static inline void* MoveItems(const GrowableArray* self, unsigned count)
{
    return ReallocateItems(Allocator(), self->items, self->size, count, 0);
}

static inline void Reallocate(GrowableArray* self, unsigned short capacity)
{
    self->items = MoveItems(self, capacity);
}

static inline void Allocate(GrowableArray* self, unsigned short capacity)
{
    self->items = AllocateItems(Allocator(), capacity * 4, 0);
}

void SetSize(GrowableArray* self, int size)
{
    if (size > self->capacity) {
        int growth;
        if (self->capacity > 0x7fff)
            growth = 0xffff - self->capacity;
        else if ((unsigned short)size > (unsigned short)(self->capacity * 2))
            growth = (unsigned short)size - self->capacity;
        else
            growth = self->capacity;
        if (growth > 0) {
            unsigned short capacity = self->capacity + (unsigned short)growth;
            if (self->items != 0)
                Reallocate(self, capacity);
            else
                Allocate(self, capacity);
            self->capacity = capacity;
        }
    }
    self->size = size;
}
#endif

#ifdef DESTROY
GrowableArray* DestroyArray(GrowableArray* self, int release)
{
    if (self != 0) {
        if (self->items != 0) {
            Allocator allocator;
            self->size = 0;
            FreeItems(&allocator, self->items);
            self->items = 0;
        }
        self->capacity = 0;
        if (release > 0)
            DeleteStorage(self);
    }
    return self;
}
#endif
}
