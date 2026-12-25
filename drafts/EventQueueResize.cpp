struct EventAllocator {
    unsigned char tag;
};

struct EventAllocContext {
    unsigned value;
};

struct QueuedEvent {
    void* event;
    void* target;
};

struct DelayedEvent {
    void* event;
    void* target;
    float delay;
};

template <class T>
struct SimpleEventArray {
    T* data;
    unsigned short count;
    unsigned short capacity;
};

extern "C" {
void* ReallocQueued(EventAllocator*, QueuedEvent*, unsigned short, unsigned short, EventAllocContext*);
void* AllocQueued(EventAllocator*, unsigned int, EventAllocContext*);
void* ReallocDelayed(EventAllocator*, DelayedEvent*, unsigned short, unsigned short, EventAllocContext*);
void* AllocDelayed(EventAllocator*, unsigned int, EventAllocContext*);

#ifdef RANGE_ResizeQueuedEvents
void ResizeQueuedEvents(SimpleEventArray<QueuedEvent>* arr, int newSize) {
    unsigned short cap = arr->capacity;
    if (newSize > cap) {
        int delta;
        if (cap > 0x7FFF) {
            delta = 0xFFFF - cap;
        } else {
            unsigned short doubled = (unsigned short)(cap * 2);
            if ((unsigned short)newSize > doubled) {
                delta = (unsigned short)newSize - cap;
            } else {
                delta = cap;
            }
        }
        if (delta > 0) {
            unsigned short newCap = (unsigned short)(cap + (unsigned short)delta);
            if (arr->data) {
                EventAllocContext ctx = {0};
                EventAllocator alloc = {0};
                arr->data = static_cast<QueuedEvent*>(ReallocQueued(&alloc, arr->data, arr->count, newCap, &ctx));
            } else {
                EventAllocContext ctx = {0};
                EventAllocator alloc = {0};
                arr->data = static_cast<QueuedEvent*>(AllocQueued(&alloc, newCap * sizeof(QueuedEvent), &ctx));
            }
            arr->capacity = newCap;
        }
    }
    arr->count = (unsigned short)newSize;
}
#endif

#ifdef RANGE_ResizeDelayedEvents
void ResizeDelayedEvents(SimpleEventArray<DelayedEvent>* arr, int newSize) {
    unsigned short cap = arr->capacity;
    if (newSize > cap) {
        int delta;
        if (cap > 0x7FFF) {
            delta = 0xFFFF - cap;
        } else {
            unsigned short doubled = (unsigned short)(cap * 2);
            if ((unsigned short)newSize > doubled) {
                delta = (unsigned short)newSize - cap;
            } else {
                delta = cap;
            }
        }
        if (delta > 0) {
            unsigned short newCap = (unsigned short)(cap + (unsigned short)delta);
            if (arr->data) {
                EventAllocContext ctx = {0};
                EventAllocator alloc = {0};
                arr->data = static_cast<DelayedEvent*>(ReallocDelayed(&alloc, arr->data, arr->count, newCap, &ctx));
            } else {
                EventAllocContext ctx = {0};
                EventAllocator alloc = {0};
                arr->data = static_cast<DelayedEvent*>(AllocDelayed(&alloc, newCap * sizeof(DelayedEvent), &ctx));
            }
            arr->capacity = newCap;
        }
    }
    arr->count = (unsigned short)newSize;
}
#endif
}
