#include "Name.h"

struct Event {
    unsigned short type;
    unsigned instigator;
    unsigned activator;
    const void* dispatch;
#ifdef NAMED_EVENT
    Name name;
#endif
};

extern "C" {
void* AllocateEvent(unsigned size);
void InitEvent(Event*, unsigned short, const unsigned*, const unsigned*);
void CopyName(Name*, const Name*);
extern const char eventTable[];
extern const char baseTable[];

Event* CloneEvent(const Event* source) {
    Event* copy = static_cast<Event*>(AllocateEvent(sizeof(Event)));
    if (copy) {
#ifdef NAMED_EVENT
        InitEvent(copy, EVENT_TYPE, &source->instigator, &source->activator);
        copy->dispatch = eventTable;
        CopyName(&copy->name, &source->name);
#else
        copy->dispatch = baseTable;
        copy->type = source->type;
        copy->instigator = source->instigator;
        copy->activator = source->activator;
#endif
    }
    return copy;
}
}
