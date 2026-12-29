#include "Scripting/ScriptArgs.h"
#include "ConversationSequence.h"

using namespace Dialogue;

namespace {
struct Dialog : Unresolved<8,0x10> {
    virtual void FadeOut(float) = 0;
    virtual void Unknown14() = 0;
    virtual bool Query18() = 0;
    virtual void Unknown1C() = 0;
    virtual bool Query20() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual void Clear() = 0;
    virtual void Unknown34() = 0;
    virtual void Show(bool, float) = 0;
    virtual void Unknown3C() = 0;
    virtual void Unknown40() = 0;
    virtual void Begin() = 0;
    virtual void End() = 0;
};
struct Setting { char unknown[0x1c]; float seconds; };
struct Overlay : Unresolved<8,0x1c> { virtual void Hide() = 0; };
struct Event {
    unsigned short type;
    unsigned actor, activator;
    const void* dispatch;
};
struct SpeakerEvent : Event {
    Name first, second;
    int mode;
};
struct ConversationEvent : Event { bool active, blocking; };
typedef __vec2x32float__ Pair;
struct Position { Pair xy, zw; } __attribute__((aligned(16)));
struct BrainEvent : Event {
    int action;
    Position position;
    unsigned target;
};
}

extern "C" {
extern int stopArgs, blockingArgs;
extern const float zero, fadeMinimum, fadeMaximum;
extern const char brainEventType[], conversationEventType[], speakerEventType[], eventType[];
extern SequenceManager* manager;
extern void* settings;
extern void* directory;
void SendEvent(void*, Event*, int);
void DestroyName(Name*, int);
void DestroyEvent(Event*, int);
bool IsActive(Conversation*);
Dialog* GetDialog(SequenceManager*);
Overlay* GetOverlay();
Setting* GetSetting(void*, const char*, const char*, float, float);
Sequence* GetRootSequence(Conversation*);
void SelectSequence(Conversation*, Sequence*);
void StartSequence(Sequence*);
Step* StepAt(Sequence*, int);
int StepCount(Sequence*);
bool IsBlocking(Sequence*);
bool IsPassive(Sequence*);
bool IsUnskippable(Sequence*);
Handle* GetActor(Conversation*);
Name* StepName(Step*);
void FinishSequence(Conversation*, bool);
void InsertFrame(Stack*, unsigned short, const Frame&);
void RemoveFrame(Stack*, int);

#ifdef RANGE_SetSequenceFlag
void SetSequenceFlag(SequenceManager* sequences, bool set) {
    if (set) sequences->flags |= 1;
    else sequences->flags &= ~1;
}
#endif

#ifdef RANGE_SetDialogFlag
void SetDialogFlag(SequenceManager* sequences, bool set) {
    if (set) sequences->flags |= 2;
    else sequences->flags &= ~2;
}
#endif

#ifdef RANGE_Script_StopConversation
int Script_StopConversation(ScriptState* state) {
    ScriptArgs args = {state};
    CheckAlignedArgs(args, 1, "Script_StopConversation", stopArgs,
                     "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle actor;
    PopHandle(&args, actor);
    BrainEvent event;
    event.type = 12;
    event.actor = actor.id;
    event.activator = 0;
    event.dispatch = brainEventType;
    BrainEvent* command = &event;
    command->position.xy = (Pair)zero;
    command->position.zw = (Pair)zero;
    event.target = 0;
    event.action = 22;
    SendEvent(directory, &event, 0);
    return 0;
}
#endif

#ifdef RANGE_Script_BlockingConvoEvent
int Script_BlockingConvoEvent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_BlockingConvoEvent", blockingArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle actor;
    bool active;
    PopBool(&args, active);
    PopHandle(&args, actor);
    if (!ResolveEntity(actor)) return 0;
    ConversationEvent event;
    event.type = 133;
    event.actor = actor.id;
    event.activator = 0;
    event.dispatch = conversationEventType;
    event.active = active;
    event.blocking = true;
    SendEvent(directory, &event, 0);
    return 0;
}
#endif

#ifdef RANGE_InitConversation
void InitConversation(Conversation* conversation) {
    conversation->frames = 0;
    conversation->count = 0;
    conversation->capacity = 0;
    conversation->actor.id = 0;
    conversation->speaker.id = 0;
    conversation->sequence = 0;
    conversation->onFinish = 0;
    conversation->index = 0;
    conversation->jumpTo = -1;
    conversation->waiting = false;
    conversation->state = 0;
    conversation->flag28 = false;
    conversation->flag29 = false;
    conversation->flag2A = true;
    conversation->fade = false;
    conversation->flag2C = false;
    conversation->flag2D = false;
    conversation->flag2E = false;
}
#endif

#ifdef RANGE_ResetConversation
void ResetConversation(Conversation* conversation) {
    IsActive(conversation);
    conversation->state = 0;
    conversation->index = 0;
    conversation->jumpTo = -1;
    conversation->waiting = false;
    conversation->onFinish = 0;
    conversation->sequence = 0;
    conversation->actor.id = 0;
    conversation->count = 0;
    conversation->flag28 = !GetDialog(manager)->Query18();
    conversation->flag29 = GetDialog(manager)->Query20();
    conversation->flag2A = true;
    conversation->fade = false;
    conversation->speaker.id = 0;
    conversation->flag2C = false;
    conversation->flag2D = false;
    conversation->flag2E = false;
}
#endif

#ifdef RANGE_SetConversationSpeaker
void SetConversationSpeaker(Conversation* conversation, const Handle& speaker) {
    if (speaker.id == conversation->speaker.id) return;
    if (conversation->speaker.id) {
        SpeakerEvent event;
        event.type = 129;
        event.actor = conversation->speaker.id;
        event.activator = 0;
        event.dispatch = speakerEventType;
        event.first.text = emptyName;
        event.second.text = emptyName;
        event.mode = 1;
        SendEvent(directory, &event, 0);
        SpeakerEvent* cleanup = &event;
        DestroyName(&cleanup->second, -1);
        DestroyName(&cleanup->first, -1);
        DestroyEvent(cleanup, 0);
    }
    conversation->speaker = speaker;
}
#endif

#ifdef RANGE_GetRootSequence
Sequence* GetRootSequence(Conversation* conversation) {
    int count = conversation->count;
    if (count > 0)
        return conversation->frames[0].sequence;
    return conversation->sequence;
}
#endif

#ifdef RANGE_SelectSequence
void SelectSequence(Conversation* conversation, Sequence* sequence) {
    conversation->sequence = sequence;
    StartSequence(sequence);
}
#endif

#ifdef RANGE_SkipConversation
bool SkipConversation(Conversation* conversation) {
    if (IsUnskippable(conversation->sequence)) return false;
    while (conversation->index < StepCount(conversation->sequence)) {
        Step* step = StepAt(conversation->sequence, conversation->index);
        if (!step->Skip())
            step->Run(conversation, zero);
        if (!conversation->waiting)
            conversation->state = 2;
        if (conversation->jumpTo >= 0) {
            conversation->index = conversation->jumpTo;
            conversation->jumpTo = -1;
        } else {
            ++conversation->index;
        }
    }
    conversation->state = 2;
    FinishSequence(conversation, false);
    return true;
}
#endif

#ifdef RANGE_BeginConversation
void BeginConversation(Conversation* conversation) {
    GetDialog(manager)->Begin();
    bool blocking = false;
    if (!IsPassive(GetRootSequence(conversation)) && IsBlocking(GetRootSequence(conversation)))
        blocking = true;
    Handle* actor = GetActor(conversation);
    ConversationEvent event;
    event.dispatch = eventType;
    event.type = 133;
    event.actor = actor->id;
    event.activator = 0;
    event.dispatch = conversationEventType;
    event.active = true;
    event.blocking = blocking;
    SendEvent(directory, &event, 0);
}
#endif

#ifdef RANGE_EndConversation
void EndConversation(Conversation* conversation) {
    GetDialog(manager)->End();
    bool blocking = IsBlocking(GetRootSequence(conversation));
    Handle* actor = GetActor(conversation);
    ConversationEvent event;
    event.dispatch = eventType;
    event.type = 133;
    event.actor = actor->id;
    event.activator = 0;
    event.dispatch = conversationEventType;
    event.active = false;
    event.blocking = blocking;
    SendEvent(directory, &event, 0);
}
#endif

#ifdef RANGE_HideConversation
void HideConversation() {
    GetOverlay()->Hide();
    GetDialog(manager)->Clear();
    GetDialog(manager)->Show(false, zero);
}
#endif

#ifdef RANGE_JumpToStep
void JumpToStep(Conversation* conversation, const Name& name) {
    for (int i = 0; i < StepCount(conversation->sequence); ++i) {
        if (StepName(StepAt(conversation->sequence, i))->text == name.text) {
            conversation->jumpTo = i;
            break;
        }
    }
}
#endif

#ifdef RANGE_PushSequence
void PushSequence(Conversation* conversation, Sequence* sequence, float) {
    int resumeAt = conversation->index + 1;
    Frame frame = {conversation->sequence, resumeAt};
    InsertFrame(conversation, conversation->count, frame);
    SelectSequence(conversation, sequence);
    conversation->index = 0;
}
#endif

#ifdef RANGE_PopSequence
void PopSequence(Conversation* conversation) {
    Frame& frame = conversation->frames[conversation->count - 1];
    int resumeAt = frame.resumeAt;
    SelectSequence(conversation, frame.sequence);
    if (conversation->count)
        RemoveFrame(conversation, conversation->count - 1);
    conversation->index = resumeAt;
}
#endif

Name* SequenceName(Sequence*);
Name* SequenceRole(Sequence*);
Sequence** GetSequence(LookupTable*, const Name&);
Array<Name>* NamesFor(LookupTable*, const Handle&);
bool HasNames(LookupTable*, const Handle&);
void NotifyRegistration(SequenceManager*);
void BindSequence(Sequence*, const Handle&);
void InsertName(Array<Name>*, unsigned short, const Name&);
void CopyEntry(Entry*, const Entry&);
void DestroyEntry(Entry*, int);
Array<Handle>* RoleActors(LookupTable*, const Name&);
void InsertActor(Array<Handle>*, unsigned short, const Handle&);
bool HasRole(LookupTable*, const Name&);
void EraseRole(LookupTable*, const Name&);
void* GetQuestGiver(EntityView*);
void GetFriendlyNameKey(Name*, void*, const Name&);
bool CanStart(SequenceManager*, const Handle&, const Name&, bool);
bool IsQueued(SequenceManager*, const Handle&, const Name&);
bool IsPlaying(SequenceManager*, const Handle&, const Name&);
unsigned short Priority(Sequence*);
void InsertEntry(Array<Entry>*, unsigned short, const Entry&);
bool ChooseSequence(SequenceManager*, Array<Entry>*);
void DestroyQueue(Array<Entry>*);

#ifdef RANGE_IsQueued
bool IsQueued(SequenceManager* self, const Handle& actor, const Name& name) {
    for (int i = 0; i < self->queue.count; ++i) {
        Entry& entry = self->queue[i];
        if (entry.actor.id == actor.id && entry.name.text == name.text)
            return true;
    }
    return false;
}
#endif

#ifdef RANGE_IsPlaying
bool IsPlaying(SequenceManager* self, const Handle& actor, const Name& name) {
    for (int i = 0; i < self->playing.count; ++i) {
        if (!IsActive(self->playing[i])) continue;
        Handle* current = GetActor(self->playing[i]);
        unsigned id = actor.id;
        if (current->id == id &&
            SequenceName(GetRootSequence(self->playing[i]))->text == name.text)
            return true;
    }
    return false;
}
#endif

#ifdef RANGE_ProcessSequenceEvent
void ProcessSequenceEvent(SequenceManager* self, const Event& event) {
    int type = event.type;
    if (type == 48) {
        for (int i = 0; i < self->playing.count; ++i)
            if (IsActive(self->playing[i]))
                FinishSequence(self->playing[i], false);
    }
}
#endif

#ifdef RANGE_RegisterSequence
inline int FindName(Array<Name>* names, const Name& name) {
    for (unsigned short i = 0; i < names->count; ++i)
        if ((*names)[i].text == name.text) return i;
    return -1;
}
void RegisterSequence(SequenceManager* self, const Handle& actor, const Name& name) {
    if (FindName(NamesFor(&self->names, actor), name) == -1) {
        NotifyRegistration(manager);
        BindSequence(*GetSequence(&self->sequences, name), actor);
        Array<Name>* names = NamesFor(&self->names, actor);
        InsertName(names, names->count, name);
    }
}
#endif

#ifdef RANGE_RegisterRole
void RegisterRole(SequenceManager* self, const Name& role, const Handle& actor) {
    Array<Handle>* actors = RoleActors(&self->roles, role);
    InsertActor(actors, actors->count, actor);
}
#endif

#ifdef RANGE_GetFriendlyName
void GetFriendlyName(Name* result, SequenceManager*, const Name& role, const Handle& actor) {
    if (actor.id) {
        void* giver = GetQuestGiver(ResolveEntity(actor));
        if (giver) {
            Name name;
            GetFriendlyNameKey(&name, giver, role);
            RetainName(&name);
            *result = name;
            ReleaseName(&name);
            return;
        }
    }
    result->text = Intern("Fail");
}
#endif

#ifdef RANGE_StartOnRole
void StartOnRole(SequenceManager* self, const Handle& actor, const Name& role) {
    Array<Entry> candidates;
    candidates.data = 0;
    candidates.count = 0;
    candidates.capacity = 0;
    if (HasNames(&self->names, actor)) {
        for (int i = 0; i < NamesFor(&self->names, actor)->count; ++i) {
            Sequence* sequence = *GetSequence(&self->sequences, (*NamesFor(&self->names, actor))[i]);
            if (SequenceRole(sequence)->text != role.text) continue;
            if (!CanStart(self, actor, (*NamesFor(&self->names, actor))[i], false)) continue;
            Entry entry;
            entry.name.text = 0;
            entry.actor = actor;
            Name& name = (*NamesFor(&self->names, actor))[i];
            RetainName(&name);
            entry.name = name;
            InsertEntry(&candidates, candidates.count, entry);
            DestroyName(&entry.name, -1);
        }
    }
    ChooseSequence(self, &candidates);
    DestroyQueue(&candidates);
}
#endif

#ifdef RANGE_StartNamedSequence
void StartNamedSequence(SequenceManager* self, const Handle& actor, const Name& name) {
    if (!HasNames(&self->names, actor)) return;
    for (int i = 0; i < NamesFor(&self->names, actor)->count; ++i) {
        if (name.text == (*NamesFor(&self->names, actor))[i].text) {
            if (!CanStart(self, actor, name, false)) return;
            if (!IsQueued(self, actor, name) && !IsPlaying(self, actor, name)) {
                Entry entry;
                entry.name.text = 0;
                entry.actor = actor;
                RetainName(const_cast<Name*>(&name));
                entry.name = name;
                if (Priority(*GetSequence(&self->sequences, name)) > 1)
                    InsertEntry(&self->queue, 0, entry);
                else
                    InsertEntry(&self->queue, self->queue.count, entry);
                DestroyName(&entry.name, -1);
            }
            break;
        }
    }
}
#endif

#ifdef RANGE_ForceNamedSequence
void ForceNamedSequence(SequenceManager* self, const Handle& actor, const Name& name) {
    if (!HasNames(&self->names, actor)) return;
    for (int i = 0; i < NamesFor(&self->names, actor)->count; ++i) {
        if (name.text == (*NamesFor(&self->names, actor))[i].text) {
            if (!IsQueued(self, actor, name) && !IsPlaying(self, actor, name)) {
                Entry entry;
                entry.name.text = 0;
                entry.actor = actor;
                RetainName(const_cast<Name*>(&name));
                entry.name = name;
                if (Priority(*GetSequence(&self->sequences, (*NamesFor(&self->names, actor))[i])) > 1)
                    InsertEntry(&self->queue, 0, entry);
                else
                    InsertEntry(&self->queue, self->queue.count, entry);
                DestroyName(&entry.name, -1);
            }
            break;
        }
    }
}
#endif
}
