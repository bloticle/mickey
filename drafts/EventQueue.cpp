struct Event {
    unsigned short type;
    unsigned short pad02;
    unsigned sender;
    unsigned pad08;
    virtual Event* Clone() const = 0;
    virtual void Unknown0C() = 0;
    virtual bool Equals(const Event*) const = 0;
};

struct EventListener;

struct QueuedEvent {
    Event* event;
    EventListener* target;
};

struct DelayedEvent {
    Event* event;
    EventListener* target;
    float delay;
};

struct QueuedEventArray {
    QueuedEvent* data;
    unsigned short count;
    unsigned short capacity;
};

struct DelayedEventArray {
    DelayedEvent* data;
    unsigned short count;
    unsigned short capacity;
};

struct EventManager {
    char pad00[0x310];
    QueuedEventArray queue;       // +0x310
    bool deduplicate;             // +0x318
    char pad319[3];
    DelayedEventArray delayed;    // +0x31C
};

extern "C" {
void ResizeQueuedEvents(QueuedEventArray*, unsigned short);
void ResizeDelayedEvents(DelayedEventArray*, unsigned short);

#ifdef RANGE_QueueEvent
void QueueEvent(EventManager* manager, Event* event, EventListener* target) {
    if (manager->deduplicate) {
        for (int i = 0; i < manager->queue.count; ++i) {
            if (manager->queue.data[(unsigned short)i].event->Equals(event))
                return;
        }
    }
    unsigned short index = manager->queue.count;
    ResizeQueuedEvents(&manager->queue, manager->queue.count + 1);
    QueuedEvent& slot = manager->queue.data[index];
    slot.event = event->Clone();
    slot.target = target;
}
#endif

#ifdef RANGE_QueueDelayedEvent
void QueueDelayedEvent(EventManager* manager, Event* event, EventListener* target, float delay) {
    unsigned short index = manager->delayed.count;
    ResizeDelayedEvents(&manager->delayed, manager->delayed.count + 1);
    DelayedEvent& slot = manager->delayed.data[index];
    slot.event = event->Clone();
    slot.target = target;
    slot.delay = delay;
}
#endif
}
