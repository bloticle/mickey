#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptContext.h"

struct PlayingArray {
    unsigned* data;
    volatile unsigned short count;
    unsigned short capacity;
};
struct AudioComponent : ComponentProperties {
    char unknown2C[8];
    PlayingArray playing;
    bool started, dirty;
    char unknown3E[2];
    void* parent;
    char unknown44[12];
    bool flag50, triggerOnRemove;
};
struct Sound {
    char unknown00[0x20];
    unsigned flags;
};
struct Setting { char unknown00[0x18]; int value; };

extern "C" {
extern PropertyDescriptor* audioProperties[];
extern void* audioManager;
extern void* ownerManager;
extern void* settings;
extern const float lower, upper;
Setting* GetSetting(void*, const char*, const char*, float, float);
AudioComponent* GetAudio(EntityView*);
bool IsInitialized();
void StopId(int);
void StopAll(unsigned);
int SetObjectSwitch(const wchar_t*, const wchar_t*, unsigned);
void Insert(PlayingArray*, unsigned, const unsigned&);
Sound* FindSound(void*, unsigned);
void RemoveOwner(void*, EntityView*);
void AddOwner(void*, EntityView*);
void BaseRemove(AudioComponent*);
void PlayTrigger(AudioComponent*, int, const Name&);
void* GetParentLink(EntityView*);
void InitComponent(AudioComponent*, EntityView*, void*, void*);
void RegisterTrigger(AudioComponent*, int);
void UpdateSound(AudioComponent*);

#ifdef RANGE_AudioStopPlaying
void StopPlaying(int id) {
    if (GetSetting(settings, "AudioPlaySFX", "1", lower, upper)->value && IsInitialized())
        StopId(id);
}
#endif

#ifdef RANGE_AudioStopPlayingOn
void StopPlayingOn(EntityView* entity) {
    if (IsInitialized()) {
        AudioComponent* audio = GetAudio(entity);
        for (int i = 0; i < audio->playing.count; ++i)
            StopAll(audio->playing.data[(unsigned short)i]);
    }
}
#endif

#ifdef RANGE_AudioStopPlayingAll
void StopPlayingAll() {
    if (IsInitialized()) StopAll(-1);
}
#endif

#ifdef RANGE_AudioSetSwitchWide
int SetSwitchWide(const wchar_t* group, const wchar_t* value, EntityView* entity) {
    AudioComponent* audio = GetAudio(entity);
    if (!IsInitialized()) return 1;
    for (int i = 0; i < audio->playing.count; ++i)
        SetObjectSwitch(group, value, audio->playing.data[(unsigned short)i]);
    return 1;
}
#endif

#ifdef RANGE_AudioAddPlaying
void AddPlaying(AudioComponent* self, unsigned id) {
    int count = self->playing.count;
    for (int i = 0; i < count; ++i)
        if (id == self->playing.data[(unsigned short)i]) return;
    Insert(&self->playing, self->playing.count, id);
}
#endif

#ifdef RANGE_AudioMarkDirty
void MarkDirty(AudioComponent* self, bool flag) {
    self->dirty = flag;
    for (int i = 0; i < self->playing.count; ++i) {
        Sound* sound = FindSound(audioManager, self->playing.data[(unsigned short)i]);
        if (sound) sound->flags |= 0x40000000;
    }
}
#endif

#ifdef RANGE_AudioDetach
void Detach(AudioComponent* self) {
    if (self->triggerOnRemove) {
        Name key = {Intern("")};
        PlayTrigger(self, 6, key);
        ReleaseName(&key);
    }
    RemoveOwner(ownerManager, self->owner);
    BaseRemove(self);
    self->parent = 0;
}
#endif

#ifdef RANGE_AudioSetParent
void SetParent(AudioComponent* self, EntityView* entity) {
    self->parent = GetParentLink(entity);
}
#endif

#ifdef RANGE_AudioInitialize
void Initialize(AudioComponent* self, EntityView* entity, void* errors, void* assets) {
    InitComponent(self, entity, errors, assets);
    PropertyByte skip;
    self->ReadBool(&audioProperties[6]->fields[0], &skip, 0);
    if (!skip) AddOwner(ownerManager, self->owner);
    self->dirty = false;
}
#endif

#ifdef RANGE_AudioRegisterTriggers
void RegisterTriggers(AudioComponent* self) {
    unsigned count;
    self->GetElementCount(&audioProperties[0]->fields[0], &count);
    for (unsigned i = 0; i < count; ++i) {
        int type;
        self->ReadInt(&audioProperties[0]->fields[0], &type, i);
        RegisterTrigger(self, type);
    }
}
#endif

#ifdef RANGE_AudioStart
void Start(AudioComponent* self) {
    if (!self->started) {
        self->started = true;
        Name key = {Intern("")};
        PlayTrigger(self, 3, key);
        ReleaseName(&key);
    }
    UpdateSound(self);
}
#endif

struct PhysicsContext {
    void* unknown;
    void* simulation;
};
struct PhysicsWorldView : World {
    char unknown6C[0x2C];
    PhysicsContext* physics;
};
struct BodyView : Unresolved<0x310, 0x35C, ComponentProperties> {
    virtual void AddToWorld(void*) = 0;
    virtual void RemoveFromWorld(void*) = 0;
};
struct ActionView : Unresolved<0x310, 0x3F0, ComponentProperties> {
    virtual void Activate() = 0;
};
BodyView* GetRigidBody(EntityView*);
ActionView* GetOther(EntityView*);
void RemoveBody(ComponentProperties*);
void AddBody(ComponentProperties*);
void FireAction(ComponentProperties*);

#ifdef RANGE_AudioRemoveBody
void RemoveBody(ComponentProperties* self) {
    BodyView* body = GetRigidBody(self->owner);
    if (body) body->RemoveFromWorld(static_cast<PhysicsWorldView*>(world)->physics->simulation);
}
#endif

#ifdef RANGE_AudioAddBody
void AddBody(ComponentProperties* self) {
    BodyView* body = GetRigidBody(self->owner);
    if (body) body->AddToWorld(static_cast<PhysicsWorldView*>(world)->physics->simulation);
}
#endif

#ifdef RANGE_AudioFireAction
void FireAction(ComponentProperties* self) {
    ActionView* target = GetOther(self->owner);
    if (target) target->Activate();
}
#endif

#ifdef RANGE_AudioScript_MakeNoticeableNoise
int Script_MakeNoticeableNoise(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    Handle owner;
    if (Count(&args) > 0) PopHandle(&args, owner);
    ScriptEvent event;
    event.instigator = world->player.id;
    event.dispatch = eventTable;
    event.type = 0x6D;
    event.activator = 0;
    SendEvent(directory, &event, 0);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
