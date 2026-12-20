#include "PaintThinnerCounterComponent.h"
struct OwnerPrefix { unsigned char unknown[8]; };
struct EntityView { unsigned char unknown; };
struct CounterOwner : OwnerPrefix, EntityView {};
extern "C" unsigned entityHandleType;
extern "C" void InitializeHandle(EntityHandle*, unsigned, EntityView*);

struct EntityHandle {
    unsigned value;

    EntityHandle& Bind(EntityView* entity) {
        unsigned type = entityHandleType;
        if (!entity) {
            value = 0;
            return *this;
        }
        InitializeHandle(this, type, entity);
        return *this;
    }
};


extern "C" const float statusMargin;
struct Event {
    unsigned fields[3];
    Event(int type, const EntityHandle& owner, const EntityHandle& source);
    virtual ~Event();
};
struct Payload {
    unsigned fields[3];
    virtual void Unknown0();


    virtual ~Payload();
};
struct EventHandle { unsigned value; EventHandle(); };
struct StatusEvent : Event {
    int before, after;
    EventHandle other;
    Payload* payload;
    StatusEvent(const EntityHandle& owner, const EntityHandle& source)
        : Event(0x75, owner, source), payload(0) {}
    ~StatusEvent() { delete payload; }
};
struct EventManager {
    void Send(Event& event, bool flag);
};
extern "C" EventManager* eventManager;
enum { Neutral, Painted, Thinned };

void PaintThinnerCounterComponent::ForceStatusChange(int status, const EntityHandle& source) {
    if (previousStatus == status)
        return;
    float original = GetCounter();
    float paint = GetPaintThreshold();
    float thinner = GetThinnerThreshold();
    bool preserve = GetPreserveStatus();
    float value = original;
    if (preserve) {
        switch (status) {
        case Painted:
            if (value < startingCounter) value = startingCounter;
            break;
        case Thinned:
            if (value > startingCounter) value = startingCounter;
            break;
        case Neutral:
            if (value >= paint) value = paint - statusMargin;
            else if (value <= thinner) value = statusMargin + thinner;
            break;
        }
    } else {
        switch (status) {
        case Painted: value = paint; break;
        case Thinned: value = thinner; break;
        case Neutral: value = startingCounter; break;
        }
    }
    if (original != value)
        SetCounter(value);

    EntityHandle self;
    StatusEvent event(self.Bind(owner), source);
    event.before = previousStatus;
    event.after = status;
    eventManager->Send(event, false);
    previousStatus = status;
}
