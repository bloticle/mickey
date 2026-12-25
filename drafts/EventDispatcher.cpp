struct Event {
    unsigned short type;      // +0x00
    unsigned short pad02;
    unsigned sender;          // +0x04
    unsigned pad08;
    virtual void Unknown00() = 0;
    virtual void Unknown04() = 0;
    virtual bool Equals(const Event*) const = 0;
};

struct EventListener {
    virtual void OnEvent(Event*) = 0;
};

struct EventFilter {
    unsigned* senders;        // +0x00
    unsigned short count;     // +0x04
    unsigned char pad06[2];
    bool enabled;             // +0x08
    unsigned char pad09[3];
    unsigned priority;        // +0x0C
};

struct EventNode {
    EventNode* next;          // +0x00
    EventListener* listener;  // +0x04
    EventFilter* filter;      // +0x08
};

struct EventMap {
    unsigned unknown00;
    unsigned bucketCount;     // +0x04
    EventNode** buckets;      // +0x08

    EventNode* First() const {
        for (unsigned i = 0; i < bucketCount; ++i) {
            if (buckets[i]) return buckets[i];
        }
        return 0;
    }

    void Advance(EventNode*& node, EventListener* listener) const {
        if (node->next) {
            node = node->next;
            return;
        }
        unsigned bucket = ((unsigned)listener % bucketCount) + 1;
        for (unsigned i = bucket; i < bucketCount; ++i) {
            node = buckets[i];
            if (node) return;
        }
        node = 0;
    }
};

struct EventManager {
    unsigned unknown00;
    unsigned maxPriority;     // +0x04
    EventMap* maps[0xB1];     // +0x08..+0x2CC
    EventMap** customMaps;    // +0x2CC
    char pad2D0[0x324 - 0x2D0];
    Event* activeEvents[10];  // +0x324
    int activeCount;          // +0x34C
};

extern "C" {
bool IsListenerFiltered(EventManager*, EventListener*);
bool FindListenerFilter(EventManager*, short, EventListener*, EventFilter**);

void SendEvent(EventManager* manager, Event* event, EventListener* target) {
    unsigned maxPriority = manager->maxPriority;
    if (manager->activeCount == 10) return;

    for (int i = 0; i < manager->activeCount; ++i) {
        if (manager->activeEvents[i] && manager->activeEvents[i]->Equals(event))
            return;
    }

    manager->activeEvents[manager->activeCount] = event;

    if (target) {
        if (IsListenerFiltered(manager, target)) return;
        EventFilter* filter;
        if (!FindListenerFilter(manager, (short)event->type, target, &filter)) return;
        if (filter->enabled) {
            if (filter->priority <= maxPriority) {
                for (int i = 0; i < filter->count; ++i) {
                    unsigned filterSender = filter->senders[(unsigned short)i];
                    if (filterSender == 0 || event->sender == 0 || filterSender == event->sender) {
                        ++manager->activeCount;
                        target->OnEvent(event);
                        --manager->activeCount;
                    }
                }
            }
        }
        return;
    }

    unsigned short type = event->type;
    EventMap* map;
    if (type & 0x8000) {
        map = manager->customMaps[type & 0x4FFF];
    } else {
        map = manager->maps[type];
    }

    ++manager->activeCount;
    for (EventNode* node = map->First(); node != 0; ) {
        EventListener* listener = node->listener;
        EventFilter* filter = node->filter;
        map->Advance(node, listener);

        if (!filter->enabled || filter->priority > maxPriority) continue;
        if (IsListenerFiltered(manager, listener)) continue;

        for (int i = 0; i < filter->count; ++i) {
            unsigned filterSender = filter->senders[(unsigned short)i];
            if (filterSender == 0 || event->sender == 0 || filterSender == event->sender) {
                listener->OnEvent(event);
            }
        }
    }
    --manager->activeCount;
}
}
