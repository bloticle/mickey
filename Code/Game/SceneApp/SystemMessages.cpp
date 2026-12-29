#include "Scripting/ScriptContext.h"
#include "Components/Dispatch.h"

struct SystemMessage : Unresolved<8, 0x14> {
    virtual void Open() = 0;
    virtual void Close(bool) = 0;
    virtual void Closed() = 0;
    Name name, firstAnswer, secondAnswer;
    bool defaultAnswers;
    int priority, state, result;
    bool wait;
};
struct MessageQueue {
    const void* dispatch;
    SystemMessage* current;
    SystemMessage* messages[16];
    int count;
    bool unknown4C, homeEnabled;
    bool (*canOpen)();
};
struct HomeState { char unknown00[4]; bool enabled; };
struct ResultEvent : ScriptEvent { int result; };
struct Setting { char unknown00[0x18]; int value; };

extern "C" {
extern HomeState* homeMenu;
extern void *handlers, *settings;
extern const float lower, upper;
extern const char systemDispatch[];
void RegisterEvent(EntityDirectory*, ScriptEvent*, SystemMessage*);
void UnregisterEvent(EntityDirectory*, ScriptEvent*, SystemMessage*);
void Broadcast(EntityDirectory*, ScriptEvent*, int);
void SetMessage(void*, Name&);
void Log(const char*, ...);
void InitBase(MessageQueue*);
void* memset(void*, int, unsigned long);
Setting* GetSetting(void*, const char*, const char*, float, float);
void EnableMenus(void*);
void DisableMenus(void*);

#ifdef RANGE_SceneUIInitSystemMessage
void InitSystemMessage(SystemMessage* self, int priority, Name& key, bool wait) {
    self->priority = priority;
    self->state = 0;
    self->result = 0;
    CopyInternedName(&self->name, key);
    self->defaultAnswers = true;
    self->wait = wait;
}
#endif

#ifdef RANGE_SceneUISetAnswers
void SetAnswers(SystemMessage* self, Name& first, Name& second) {
    CopyInternedName(&self->firstAnswer, first);
    CopyInternedName(&self->secondAnswer, second);
    self->defaultAnswers = false;
}
#endif

inline void InitEvent(ScriptEvent& event, unsigned short type) {
    event.dispatch = eventTable;
    event.type = type;
    event.instigator = 0;
    event.activator = 0;
}

#ifdef RANGE_SceneUIOpenMessage
void OpenMessage(SystemMessage* self) {
    self->state = 1;
    ScriptEvent result;
    InitEvent(result, 0x98);
    RegisterEvent(directory, &result, self);
    SetMessage(handlers, self->name);
    ScriptEvent opened;
    InitEvent(opened, 0x99);
    Broadcast(directory, &opened, 0);
    Log("SysMsg Open - %s\n", self->name.text);
}
#endif

#ifdef RANGE_SceneUICloseMessage
void CloseMessage(SystemMessage* self) {
    self->state = 2;
    ScriptEvent closing;
    InitEvent(closing, 0x9A);
    Broadcast(directory, &closing, 0);
    Log("SysMsg Closing - %s\n", self->name.text);
    if (!self->wait) self->Closed();
}
#endif

#ifdef RANGE_SceneUIMessageClosed
void MessageClosed(SystemMessage* self) {
    ScriptEvent result;
    InitEvent(result, 0x98);
    UnregisterEvent(directory, &result, self);
    self->state = 0;
    Log("SysMsg Closed - %s\n", self->name.text);
}
#endif

#ifdef RANGE_SceneUISetResult
void SetResult(SystemMessage* self, ResultEvent* event) {
    switch (event->result) {
    case 1: self->result = 1; break;
    case 2: self->result = 2; break;
    default: self->result = 0; break;
    }
    self->Closed();
}
#endif

#ifdef RANGE_SceneUIInitQueue
MessageQueue* InitQueue(MessageQueue* self) {
    InitBase(self);
    self->dispatch = systemDispatch;
    self->current = 0;
    self->count = 0;
    memset(self->messages, 0, sizeof(self->messages));
    return self;
}
#endif

#ifdef RANGE_SceneUIEnqueue
void Enqueue(MessageQueue* self, SystemMessage* message) {
    if (GetSetting(settings, "EnableSystemMessages", "true", lower, upper)->value) {
        SystemMessage* previous;
        int i = self->count;
        while (i > 0) {
            previous = self->messages[i - 1];
            if (previous->priority <= message->priority) break;
            self->messages[i] = previous;
            --i;
        }
        self->messages[i] = message;
        ++self->count;
    }
}
#endif

#ifdef RANGE_SceneUIDequeue
void Dequeue(MessageQueue* self, SystemMessage* message) {
    if (GetSetting(settings, "EnableSystemMessages", "true", lower, upper)->value) {
        for (int i = 0; i < self->count; ++i) {
            if (self->messages[i] == message) {
                --self->count;
                for (; i < self->count; ++i) self->messages[i] = self->messages[i + 1];
                self->messages[i] = 0;
                break;
            }
        }
    }
}
#endif

#ifdef RANGE_SceneUIHasMessage
bool HasMessage(MessageQueue* self, SystemMessage* message) {
    if (self->current == message) return true;
    for (int i = 0; i < self->count; ++i)
        if (self->messages[i] == message) return true;
    return false;
}
#endif

#ifdef RANGE_SceneUIStepMessages
void StepMessages(MessageQueue* self) {
    if (self->current && self->current != self->messages[0] && self->current->state == 1)
        self->current->Close(true);
    bool replacing = false;
    if (self->current && self->current->state == 0) {
        self->current = 0;
        if (!self->messages[0]) {
            homeMenu->enabled = self->homeEnabled;
            EnableMenus(handlers);
        } else replacing = true;
    }
    if (!self->current && self->messages[0] && (!self->canOpen || self->canOpen())) {
        if (!replacing) {
            DisableMenus(handlers);
            self->homeEnabled = homeMenu->enabled;
            homeMenu->enabled = false;
        }
        self->current = self->messages[0];
        self->current->Open();
    }
}
#endif
}
