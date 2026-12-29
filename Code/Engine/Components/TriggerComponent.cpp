#include "ReferenceCount.h"
#include "Entities/ActorView.h"
#include "Scripting/ScriptContext.h"

struct TriggerBody;
struct Collidable {
    char unknown00[0x10];
    signed char ownerOffset;
    char unknown11[7];
    unsigned char type;

    TriggerBody* Body() {
        if ((int)type == 1)
            return reinterpret_cast<TriggerBody*>(reinterpret_cast<char*>(this) + ownerOffset);
        return 0;
    }
};
struct TriggerTimer {
    virtual void Reset(float);
    unsigned unknown04;
    unsigned long long snapshot;
};
struct Contact {
    Collidable* object;
    bool entered, leaving;
    int overlaps;
    char unknown0C[4];
    TriggerTimer timer;
};
struct ContactListener {
    virtual void Enter(JPSGeneralEntity*, TriggerBody*) = 0;
    virtual void Leave(JPSGeneralEntity*, TriggerBody*) = 0;
};
template<class T> struct TriggerArray {
    T* data;
    unsigned short count, capacity;
    T& operator[](unsigned short i) { return data[i]; }
};
typedef TriggerArray<ContactListener*> Listeners;
typedef TriggerArray<Contact> Contacts;
struct Trigger;
struct PairEntry { virtual void Destroy(int) = 0; Trigger* parent; Collidable* object; };
struct TriggerInterface : Disableable {
    virtual bool Disabled() = 0;
};
struct Trigger : Unresolved<0x2F8, 0x334, TriggerInterface> {
    virtual void Enter(EntityView*) = 0;
    virtual void Leave(EntityView*) = 0;
    virtual void Stay(EntityView*, float) = 0;
    char unknown04[0x18];
    JPSGeneralEntity* owner;
    unsigned char disabled : 1;
    char unknown21[0x1F];
    Listeners listeners;
    unsigned layerMask;
    float lastTime;
    bool unlimited, notify;
    Contacts contacts;
    PairEntry** pairs;
    int pairCount;
};

extern "C" {
extern bool suppressEvents;
extern const float zero;
EntityView* GetActor(Contact*);
void ProcessContacts(Trigger*, float);
void InsertListener(Listeners*, unsigned short, ContactListener* const&);
void RemoveContact(Contacts*, unsigned);
void TriggerEmpty(Trigger*);

#ifdef RANGE_TriggerMask
void TriggerMask(unsigned* mask, int layer) {
    *mask |= 1u << layer;
    if (layer == 3)
        *mask |= 1u << 18;
    else if (layer == 4)
        *mask |= 1u << 20;
}
#endif

#ifdef RANGE_TriggerClear
void TriggerClear(Trigger* self, const ScriptEvent& event) {
    if ((int)event.type == 0x3B) {
        for (int i = self->contacts.count - 1; i >= 0; --i) {
            self->contacts[i].leaving = true;
            self->Leave(GetActor(&self->contacts[i]));
        }
    }
}
#endif

#ifdef RANGE_TriggerInitialize
struct TriggerSubscriber { char unknown[12]; };
struct TriggerComponent : ComponentProperties, TriggerSubscriber {};
struct EntitySettings : Unresolved<0x1F0, 0x298, NamedComponent> {
    virtual void ReadInt(const Name*, int*, unsigned) = 0;
};
extern const Name setting;
void InitComponent(TriggerComponent*, EntityView*, void*, void*);
void Subscribe(EntityDirectory*, const ScriptEvent&, TriggerSubscriber*);
inline void AssignOwner(ScriptEvent& event, JPSGeneralEntity* entity) {
    Handle handle = HandleFor(entity);
    event.instigator = handle.id;
}
void TriggerInitialize(TriggerComponent* self, EntityView* entity, void* errors, void* assets) {
    InitComponent(self, entity, errors, assets);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.type = 0xB1;
    event.instigator = 0;
    event.activator = 0;
    AssignOwner(event, self->owner);
    event.type = 0x3B;
    Subscribe(directory, event, self);
    int value = 0;
    reinterpret_cast<EntitySettings*>(self->owner)->ReadInt(&setting, &value, 0);
}
#endif

#ifdef RANGE_RemoveContact
void RemoveContact(Contacts* contacts, unsigned position) {
    unsigned short index = position;
    --contacts->count;
    unsigned short last = contacts->count;
    if (index != last) {
        Contact& source = (*contacts)[last];
        Contact& dest = (*contacts)[index];
        dest.object = source.object;
        dest.entered = source.entered;
        dest.leaving = source.leaving;
        dest.overlaps = source.overlaps;
        dest.timer.snapshot = source.timer.snapshot;
    }
}
#endif

#ifdef RANGE_AddTriggerListener
void AddTriggerListener(Trigger* self, ContactListener* listener) {
    InsertListener(&self->listeners, self->listeners.count, listener);
}
#endif

#ifdef RANGE_RemoveTriggerListener
void RemoveTriggerListener(Trigger* self, ContactListener* listener) {
    for (int i = 0; i < self->listeners.count; ++i) {
        if (self->listeners[i] == listener) {
            unsigned short index = i;
            --self->listeners.count;
            unsigned short last = self->listeners.count;
            if (index != last)
                self->listeners[index] = self->listeners[last];
            return;
        }
    }
}
#endif

#ifdef RANGE_TriggerSetDisabled
void TriggerSetDisabled(Trigger* self, bool disabled) {
    if (disabled != self->Disabled()) {
        self->disabled = disabled;
        ProcessContacts(self, zero);
        for (int i = 0; i < self->contacts.count; ++i) {
            if (disabled) {
                if (!self->contacts[i].leaving)
                    self->Leave(GetActor(&self->contacts[i]));
            } else {
                self->contacts[i].timer.Reset(zero);
                if (zero != self->lastTime)
                    self->Enter(GetActor(&self->contacts[i]));
            }
        }
    }
}
#endif

#ifdef RANGE_TriggerLeaveContact
void TriggerLeaveContact(Trigger* self, Collidable* object) {
    for (int i = 0; i < self->contacts.count; ++i) {
        if (self->contacts[i].object == object) {
            --self->contacts[i].overlaps;
            if (self->contacts[i].overlaps > 0)
                return;
            self->contacts[i].entered = false;
            self->contacts[i].leaving = true;
            TriggerBody* body = object ? object->Body() : 0;
            if (body) {
                for (int j = 0; j < self->listeners.count; ++j)
                    self->listeners[j]->Leave(self->owner, body);
            }
        }
    }
}
#endif

#ifdef RANGE_TriggerPulse
void TriggerPulse(Trigger* self, EntityView* actor) {
    if (self->owner) {
        Handle owner = HandleFor(self->owner);
        Handle other = HandleFor(actor);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.type = 8;
        event.instigator = owner.id;
        event.activator = other.id;
        SendEvent(directory, &event, 0);
    }
}
#endif

#ifdef RANGE_TriggerEvents
void TriggerEnter(Trigger* self, EntityView* actor) {
    if (self->owner && !suppressEvents) {
        Handle owner = HandleFor(self->owner);
        Handle other = HandleFor(actor);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.type = 5;
        event.instigator = owner.id;
        event.activator = other.id;
        SendEvent(directory, &event, 0);
    }
}

void TriggerLeave(Trigger* self, EntityView* actor) {
    if (self->owner && !suppressEvents) {
        Handle owner = HandleFor(self->owner);
        Handle other = HandleFor(actor);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.type = 6;
        event.instigator = owner.id;
        event.activator = other.id;
        SendEvent(directory, &event, 0);
    }
}

void TriggerEmpty(Trigger* self) {
    if (self->owner) {
        Handle owner = HandleFor(self->owner);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.type = 7;
        event.instigator = owner.id;
        event.activator = 0;
        SendEvent(directory, &event, 0);
    }
}
#endif

#ifdef RANGE_TriggerAccepts
struct TriggerProperties {
    PropertyDescriptor* layers;
    PropertyDescriptor* startDisabled;
    PropertyDescriptor* interval;
    PropertyDescriptor* limit;
    PropertyDescriptor* trackedGroups;
};
struct GroupProperties {
    PropertyDescriptor* unknown[6];
    PropertyDescriptor* groups;
};
extern TriggerProperties triggerProperties;
extern GroupProperties groupProperties;
ComponentProperties* GetGroupComponent(EntityView*);

bool TriggerAccepts(ComponentProperties* self, EntityView* entity) {
    unsigned filters = 0;
    self->GetElementCount(&triggerProperties.trackedGroups->fields[0], &filters);
    if (!filters)
        return true;
    if (!entity)
        return false;
    ComponentProperties* groups = GetGroupComponent(entity);
    if (!groups)
        return false;
    unsigned count = 0;
    groups->GetElementCount(&groupProperties.groups->fields[0], &count);
    if (!count)
        return false;
    for (unsigned i = 0; i < filters; ++i) {
        Name filter = {emptyName};
        self->ReadName(&triggerProperties.trackedGroups->fields[0], &filter, i);
        for (unsigned j = 0; j < count; ++j) {
            Name group = {emptyName};
            groups->ReadName(&groupProperties.groups->fields[0], &group, j);
            if (group.text == filter.text) {
                ReleaseName(&group);
                ReleaseName(&filter);
                return true;
            }
            ReleaseName(&group);
        }
        ReleaseName(&filter);
    }
    return false;
}
#endif

#ifdef RANGE_TriggerPairInit
struct PairStorage {
    const void* dispatch;
    Trigger* parent;
    Collidable* object;
};
extern const char pairTable[];
PairStorage* TriggerPairInit(PairStorage* pair, Collidable* object, Trigger* parent) {
    pair->parent = parent;
    pair->dispatch = pairTable;
    pair->object = object;
    return pair;
}
#endif

#ifdef RANGE_TriggerPairRemoved
struct TriggerBody {
    char unknown00[0x10];
    Collidable collidable;
};
void TriggerDetach(Trigger*, Collidable*);
void DetachPair(TriggerBody*, PairEntry*);

void TriggerPairRemoved(PairEntry* self, TriggerBody* body) {
    if (self->parent)
        TriggerDetach(self->parent, &body->collidable);
    DetachPair(body, self);
    if (self)
        self->Destroy(1);
}
#endif

inline void ClearRegistrationName(Name& name) {
    if (name.text) {
        Name previous = name;
        name.text = Intern(0);
        ReleaseName(&previous);
    }
}

#ifdef RANGE_TriggerReleaseProperties
struct RegisteredProperty {
    virtual void Destroy(int) = 0;
    Name fields[4];
};
struct Registration {
    char unknown00[0xB41];
    bool active;
    RegisteredProperty* properties[7];
    char unknownB60[12];
    Name first;
    char unknownB70[12];
    Name second;
    char unknownB80[16];
    Name third;
    char unknownB94[12];
    Name fourth;
};
extern Registration registration;
void ResetPropertyName(Name*, int);
void TriggerReleaseProperties() {
    Registration& table = registration;
    RegisteredProperty* property;
    RegisteredProperty** cursor = table.properties;
    for (int i = 0; i < 7; ++i, ++cursor) {
        property = *cursor;
        ResetPropertyName(&property->fields[0], 0);
        ResetPropertyName(&property->fields[1], 0);
        ResetPropertyName(&property->fields[2], 0);
        ResetPropertyName(&property->fields[3], 0);
        if (property)
            property->Destroy(1);
    }
    ClearRegistrationName(table.first);
    ClearRegistrationName(table.second);
    ClearRegistrationName(table.third);
    ClearRegistrationName(table.fourth);
    table.active = false;
}
#endif

#ifdef RANGE_TriggerDestroy
struct TriggerResource : ReferenceCounted { unsigned references; };
struct TriggerStorage {
    char unknown00[0x2C];
    char subscriber[8];
    TriggerResource* resource;
    char unknown38[8];
    Listeners listeners;
    char unknown48[12];
    Contacts contacts;
    char pairs[12];
    char unknown68[16];
};
struct ListenerAllocator { unsigned char unknown; };
void ClearPairs(void*);
void DestroyPairs(void*, int);
void DestroyContactArray(Contacts*);
void FreeListeners(ListenerAllocator*, ContactListener**);
void DestroySubscriber(void*, int);
void DestroyBase(TriggerStorage*, int);
void NiDeleteObject(void*, unsigned);
TriggerStorage* TriggerDestroy(TriggerStorage* self, int mode) {
    if (self) {
        void* pairs = self->pairs;
        if (pairs) {
            ClearPairs(pairs);
            DestroyPairs(pairs, 0);
        }
        Contacts* contacts = &self->contacts;
        if (contacts)
            DestroyContactArray(contacts);
        Listeners* listeners = &self->listeners;
        if (listeners) {
            if (self->listeners.data) {
                self->listeners.count = 0;
                ListenerAllocator allocator;
                FreeListeners(&allocator, self->listeners.data);
                self->listeners.data = 0;
            }
            self->listeners.capacity = 0;
        }
        TriggerResource** slot = &self->resource;
        if (slot) {
            TriggerResource* resource = self->resource;
            if (resource && DecrementReference(resource->references) == 0)
                resource->DeleteThis();
        }
        DestroySubscriber(self->subscriber, 0);
        DestroyBase(self, 0);
        if (mode > 0)
            NiDeleteObject(self, 0x78);
    }
    return self;
}
#endif

#ifdef RANGE_TriggerConfigure
struct VolumeSource : Unresolved<0x310, 0x320, ComponentProperties> {
    virtual void* GetVolume() = 0;
};
struct TriggerVolume : PropertyWriter {
    virtual void OtherState() = 0;
    virtual void SetDisabled(PropertyByte) = 0;
    char unknown04[0x18];
    JPSGeneralEntity* owner;
    char unknown20[0x14];
    VolumeSource* source;
    void* volume;
    void* callback;
    Listeners listeners;
    unsigned mask;
    float lastTime;
    bool unlimited;
};
extern PropertyDescriptor* triggerProperties[];
void TriggerMask(unsigned*, int);
const int& GetLimit(TriggerVolume*);
VolumeSource* GetVolumeSource(EntityView*);
void PrepareVolume(void*);
void TriggerInstall(TriggerVolume*);

void TriggerConfigure(TriggerVolume* self) {
    unsigned count = 0;
    self->GetElementCount(&triggerProperties[0]->fields[0], &count);
    for (unsigned i = 0; i < count; ++i) {
        int layer = 0;
        self->ReadInt(&triggerProperties[0]->fields[0], &layer, i);
        TriggerMask(&self->mask, layer);
    }
    if (GetLimit(self) > 0)
        self->unlimited = false;

    PropertyByte disabled = 0;
    self->ReadBool(&triggerProperties[1]->fields[0], &disabled, 0);
    self->SetDisabled(disabled);

    VolumeSource* source = GetVolumeSource(self->owner);
    if (source) {
        VolumeSource* old = self->source;
        if (old != source) {
            if (old && DecrementReference(old->references) == 0)
                old->DeleteThis();
            self->source = source;
            if (source)
                IncrementReference(source->references);
        }
        self->volume = source->GetVolume();
    }
    if (self->volume) {
        PrepareVolume(self->volume);
        if (!self->callback)
            TriggerInstall(self);
    }
}
#endif

#ifdef RANGE_TriggerPlaneProxyRelease
struct PlaneRegistration {
    char unknown00[0xB00];
    Name component;
    char unknownB04[12];
    Name display;
    char unknownB14[12];
    Name size;
    char unknownB24[12];
    Name geometry;
};
extern PlaneRegistration registration;
void TriggerPlaneProxyRelease() {
    PlaneRegistration& table = registration;
    ClearRegistrationName(table.component);
    ClearRegistrationName(table.display);
    ClearRegistrationName(table.size);
    ClearRegistrationName(table.geometry);
}
#endif

#ifdef RANGE_CreateTrigger
struct TriggerInstance {
    const void* table;
    unsigned references;
    const void* properties;
    char unknown0C[0x20];
    const void* subscriber;
    bool registered;
    char unknown31[3];
    void* source;
    void* volume;
    void* callback;
    Listeners listeners;
    unsigned mask;
    float lastTime;
    bool unlimited, notify;
    Contacts contacts;
    char pairs[12];
    char interval[8];
    char limit[8];
};
extern const char triggerTable[], triggerCategory[], triggerType[];
TriggerInstance* NiNewObject(unsigned, unsigned*);
void ConstructBase(TriggerInstance*, const char*, const char*, int, void*);
void ConstructSubscriber(const void**);
void InitSource(void**, int);
void InitListeners(Listeners*, unsigned);
void InitContacts(Contacts*, unsigned);
void InitPairs(void*);
void InitInterval(void*);
void InitLimit(void*);
TriggerInstance* CreateTrigger(void*, void* context) {
    unsigned flags = 0;
    TriggerInstance* self = NiNewObject(sizeof(TriggerInstance), &flags);
    if (self) {
        ConstructBase(self, triggerCategory, triggerType, 7, context);
        ConstructSubscriber(&self->subscriber);
        self->table = triggerTable;
        self->properties = triggerTable + 0x10;
        self->subscriber = triggerTable + 0x318;
        self->registered = false;
        InitSource(&self->source, 0);
        self->volume = 0;
        self->callback = 0;
        InitListeners(&self->listeners, 14);
        self->mask = 0;
        self->lastTime = zero;
        self->unlimited = true;
        self->notify = true;
        InitContacts(&self->contacts, 0);
        InitPairs(self->pairs);
        InitInterval(self->interval);
        InitLimit(self->limit);
    }
    return self;
}
#endif

#ifdef RANGE_ConstructContactRange
struct ContactStorage { char fields[16]; const void* timer; char timerState[12]; };
extern const char timerTable[];
void InitTimer(const void**);
void ConstructContactRange(void*, ContactStorage* first, int count) {
    ContactStorage* storage = first;
    for (int i = 0; i < count; ++storage, ++i) {
        if (storage) {
            InitTimer(&storage->timer);
            storage->timer = timerTable;
        }
    }
}
#endif
}
