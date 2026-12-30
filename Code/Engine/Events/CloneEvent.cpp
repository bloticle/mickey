#include "Name.h"

struct Event {
    unsigned short type;
    unsigned instigator;
    unsigned activator;
    const void* dispatch;
#ifdef NAMED_EVENT
    Name name;
#elif defined(PAYLOAD_EVENT)
    unsigned payload;
#ifdef EVENT_FLAG
    unsigned char flag;
#endif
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
#elif defined(PAYLOAD_EVENT)
        copy->dispatch = baseTable;
        unsigned instigator = source->instigator;
        copy->type = EVENT_TYPE;
        unsigned activator = source->activator;
        copy->instigator = instigator;
        unsigned payload = source->payload;
        copy->activator = activator;
        copy->dispatch = eventTable;
        copy->payload = payload;
#ifdef EVENT_FLAG
        copy->flag = source->flag;
#endif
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
