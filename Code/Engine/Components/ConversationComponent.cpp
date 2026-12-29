#include "Entities/ActorView.h"
#include "ReferenceCount.h"
#include "Scripting/ScriptContext.h"

struct PortraitTexture : ReferenceCounted {
    unsigned references;
};
struct ConversationListener { char unknown[0xC]; };
struct QuestGiver : ComponentProperties, ConversationListener {
    PortraitTexture* portrait;
};
struct ConversationProperties {
    PropertyDescriptor* roles;
    PropertyDescriptor* beckonRadius;
    PropertyDescriptor* unknown08[2];
    PropertyDescriptor* sequenceNames;
    PropertyDescriptor* unknown14[4];
    PropertyDescriptor* questGiver;
    PropertyDescriptor* friendlyNames;
    PropertyDescriptor* autoQuestDisabled;
};
struct ConversationState {
    char unknown00[0x1C];
    JPSGeneralEntity* owner;
    unsigned char disabled : 1;
};
struct CompanionSwitch {
    char unknown00[12];

    Disableable* Controller() {
        return reinterpret_cast<Disableable*>(unknown00 + 12);
    }
};
struct SequenceManager;

extern "C" {
extern ConversationProperties properties;
extern const float zero;
extern SequenceManager* sequences;
void NotifySequences(SequenceManager*, const Handle&);
CompanionSwitch* GetCompanion(EntityView*);
unsigned FixedString_Length(const Name&);

struct ErrorInterface;
struct AssetManager;
void InitComponent(QuestGiver*, EntityView*, ErrorInterface*, AssetManager*);
void Subscribe(EntityDirectory*, const ScriptEvent&, void*);
bool LoadSequence(SequenceManager*, const Name&, Name&, EntityView*, ErrorInterface*, AssetManager*);
void AddSequence(SequenceManager*, const Handle&, const Name&);
void RemoveSequences(SequenceManager*, const Handle&);
void AddRole(SequenceManager*, const Name&, const Handle&);
void RemoveRole(SequenceManager*, const Name&, const Handle&);
bool UnloadIconTexture(QuestGiver*);
void RemoveComponent(QuestGiver*);

#ifdef RANGE_ConversationInitialize
void InitializeConversation(QuestGiver* self, EntityView* entity, ErrorInterface* errors, AssetManager* assets) {
    InitComponent(self, entity, errors, assets);
    Handle owner = HandleFor(self->owner);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.activator = 0;
    event.type = 14;
    event.instigator = owner.id;
    Subscribe(directory, event, static_cast<ConversationListener*>(self));

    unsigned count = 0;
    self->GetElementCount(&properties.sequenceNames->fields[0], &count);
    for (unsigned i = 0; i < count; ++i) {
        Name path = {emptyName};
        self->ReadName(&properties.sequenceNames->fields[0], &path, i);
        Name sequence = {emptyName};
        if (LoadSequence(sequences, path, sequence, entity, errors, assets))
            AddSequence(sequences, owner, sequence);
        ReleaseName(&sequence);
        ReleaseName(&path);
    }

    unsigned roles = 0;
    self->GetElementCount(&properties.roles->fields[0], &roles);
    for (unsigned i = 0; i < roles; ++i) {
        Name role = {emptyName};
        self->ReadName(&properties.roles->fields[0], &role, i);
        if (FixedString_Length(role)) AddRole(sequences, role, owner);
        ReleaseName(&role);
    }
}
#endif

#ifdef RANGE_ConversationRemove
void RemoveConversation(QuestGiver* self) {
    Handle owner = HandleFor(self->owner);
    unsigned count = 0;
    self->GetElementCount(&properties.sequenceNames->fields[0], &count);
    if (count) {
        Handle current = HandleFor(self->owner);
        RemoveSequences(sequences, current);
    }

    unsigned roles = 0;
    self->GetElementCount(&properties.roles->fields[0], &roles);
    for (unsigned i = 0; i < roles; ++i) {
        Name role = {emptyName};
        self->ReadName(&properties.roles->fields[0], &role, i);
        if (FixedString_Length(role)) RemoveRole(sequences, role, owner);
        ReleaseName(&role);
    }
    UnloadIconTexture(self);
    RemoveComponent(self);
}
#endif

#ifdef RANGE_ConversationEvent
void HandleConversationEvent(QuestGiver* self, const ScriptEvent& event) {
    if (event.type == 14) {
        Handle owner = HandleFor(self->owner);
        NotifySequences(sequences, owner);
    }
}
#endif

inline void AssignTexture(QuestGiver* self, PortraitTexture* value) {
    PortraitTexture* old = self->portrait;
    if (old != value) {
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        PortraitTexture* target = value;
        self->portrait = target;
        if (target) IncrementReference(target->references);
    }
}

#ifdef RANGE_ConversationPortrait
bool UnloadIconTexture(QuestGiver* self) {
    if (self->portrait) AssignTexture(self, 0);
    return true;
}

void GetPortraitTexture(PortraitTexture** out, QuestGiver* self) {
    PortraitTexture* texture = self->portrait;
    *out = texture;
    if (texture) IncrementReference(texture->references);
}

float GetBeckonRadius(QuestGiver* self) {
    float radius = zero;
    self->ReadFloat(&properties.beckonRadius->fields[0], &radius, 0);
    return radius;
}
#endif

#ifdef RANGE_ConversationFlags
void SetQuestGiver(QuestGiver* self, PropertyByte value) {
    self->WriteBool(&properties.questGiver->fields[0], value, 0);
}

void DisableAutoQuestGiver(QuestGiver* self, PropertyByte value) {
    self->WriteBool(&properties.autoQuestDisabled->fields[0], value, 0);
}

PropertyByte AutoQuestGiverDisabled(QuestGiver* self) {
    PropertyByte value = 0;
    self->ReadBool(&properties.autoQuestDisabled->fields[0], &value, 0);
    return value;
}
#endif

#ifdef RANGE_ConversationFriendlyName
void GetFriendlyNameKey(Name* result, QuestGiver* self, const Name& role) {
    unsigned count = 0;
    if ((PropertyByte)self->GetElementCount(&properties.roles->fields[0], &count)) {
        unsigned index = -1;
        for (unsigned i = 0; i < count; ++i) {
            Name candidate = {emptyName};
            if ((PropertyByte)self->ReadName(&properties.roles->fields[0], &candidate, i) &&
                candidate.text == role.text) {
                index = i;
                ReleaseName(&candidate);
                break;
            }
            ReleaseName(&candidate);
        }
        if (index != (unsigned)-1) {
            unsigned overrides = 0;
            if ((PropertyByte)self->GetElementCount(&properties.friendlyNames->fields[0], &overrides) &&
                index < overrides) {
                Name name = {emptyName};
                if ((PropertyByte)self->ReadName(&properties.friendlyNames->fields[0], &name, index) &&
                    FixedString_Length(name)) {
                    RetainName(&name);
                    *result = name;
                    ReleaseName(&name);
                    return;
                }
                ReleaseName(&name);
            }
        }
    }
    RetainName(const_cast<Name*>(&role));
    *result = role;
}
#endif

#ifdef RANGE_ConversationDisabled
void SetConversationDisabled(ConversationState* self, bool disabled) {
    self->disabled = disabled;
    CompanionSwitch* companion = GetCompanion(self->owner);
    if (companion) companion->Controller()->SetDisabled(disabled);
}
#endif
}
