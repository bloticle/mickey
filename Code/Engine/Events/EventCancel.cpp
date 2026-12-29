struct EventAllocTag {
    unsigned char tag;
};

struct EventAllocCtx {
    unsigned value;
};

struct CancelableEvent {
    unsigned short type;
    unsigned short pad02;
    unsigned sender;
    unsigned pad08;
    virtual void Pad08() = 0; // +0x08
    virtual ~CancelableEvent() = 0; // +0x0C deleting dtor
};

struct EventListener;

struct QueuedEvent {
    CancelableEvent* event;
    EventListener* target;
};

struct DelayedEvent {
    CancelableEvent* event;
    EventListener* target;
    float delay;
};

extern "C" {
void* ShrinkDelayed(EventAllocTag*, void*, unsigned short, unsigned short, EventAllocCtx*);
void FreeDelayed(EventAllocTag*, void*);
}

template <typename T>
struct EventArray {
    T* data;
    unsigned short count;
    unsigned short cap;

    void RemoveAt(unsigned short index) {
        --count;
        for (unsigned short j = index; j < count; ++j) {
            data[j] = data[j + 1];
        }
    }

    void Compact() {
        if (count == cap) {
            return;
        }
        if (data) {
            if (count > 0) {
                EventAllocCtx ctx = {0};
                EventAllocTag tag = {0};
                data = static_cast<T*>(ShrinkDelayed(&tag, data, count, count, &ctx));
            } else {
                EventAllocTag tag = {0};
                FreeDelayed(&tag, data);
                data = 0;
            }
            cap = count;
        }
    }
};

struct EventManager {
    char pad00[0x310];
    EventArray<QueuedEvent> queued;    // +0x310
    char pad318[4];
    EventArray<DelayedEvent> delayed;  // +0x31C
};

extern "C" {

#ifdef RANGE_CancelQueuedEvents
void CancelQueuedEvents(EventManager* manager, EventListener* target) {
    for (int i = manager->queued.count - 1; i >= 0; --i) {
        QueuedEvent& entry = manager->queued.data[(unsigned short)i];
        if (entry.target == target) {
            delete entry.event;
            manager->queued.RemoveAt((unsigned short)i);
        }
    }
}
#endif

#ifdef RANGE_CancelDelayedEvents
void CancelDelayedEvents(EventManager* manager, EventListener* target) {
    bool removed = false;
    for (int i = manager->delayed.count - 1; i >= 0; --i) {
        DelayedEvent& entry = manager->delayed.data[(unsigned short)i];
        if (entry.target == target) {
            removed = true;
            delete entry.event;
            manager->delayed.RemoveAt((unsigned short)i);
        }
    }
    if (removed) {
        manager->delayed.Compact();
    }
}
#endif
}
