#include "InputManager.h"

struct Motion {
    float x, y, z;
    unsigned buttons;
};
struct MotionBuffer {
    Motion* data;
    int capacity, first, next, count;
    void Clear() { first = 0; next = 0; count = 0; }
    Motion& At(int i) { return data[(first + i) % capacity]; }
    void Push(const Motion& sample) {
        data[next] = sample;
        if (count < capacity) {
            next = (next + 1) % capacity;
            ++count;
        } else {
            next = (next + 1) % capacity;
            first = (first + 1) % capacity;
        }
    }
};
struct Gesture {
    virtual void Destroy() = 0;
    virtual float Sample(MotionBuffer*, bool) = 0;
    Name name;
};
struct MotionManager {
    MotionBuffer* remotes[4];
    MotionBuffer* extensions[4];
    MotionBuffer filtered;
    Gesture** gestures;
    unsigned short count, capacity;
    unsigned buttons[4];
};
struct MotionReading {
    char unknown00[12];
    float x, y, z;
    char unknown18[0x50];
    float extX, extY, extZ;
    char unknown74[0x7C];
};
struct Error { int line, column; const char* message; const char* detail; };
extern "C" {
extern const float zero, inactive, half;
extern int remoteTimer[], extensionTimer[];
extern MotionManager* remoteManager;
extern InputManager* inputManager;
extern const char feedbackTable[];
int FilterMotion(MotionManager*, MotionBuffer*, unsigned);
float Cutoff(MotionManager*);
void* NiNewObject(unsigned, unsigned*);
InputManager* InitManager(void*);
PlayerFeedback* InitFeedback(PlayerFeedback*);
void RecordMotion(void*, void*, int, int, MotionReading*);
bool ParseFile(InputManager*, const char*, Error*);
int GetMapping(InputEvent*);
Action* InitAction(void*, const Name&);
void InsertAction(Action***, unsigned, Action* const&);
Action* FindAction(InputManager*, const Name&);
Action* FindContext(InputManager*, const Name&);
void ResetDevices(InputManager*);
Name& GetActionId(InputEvent*);
Devices* GetDevices(InputManager*);
int GetControl(InputManager*, int);
float GetControlValue(InputManager*, Controller*, int);
float GetTime();
bool PlayerRange(InputManager*, int, int, int&, int&);

#ifdef RANGE_InputSampleBinding
float SampleBinding(MotionManager* self, const Name& key, int flags, int player, unsigned mask) {
    int first, last;
    if (player == 4) {
        first = 0;
        last = 3;
    } else {
        first = last = player;
    }
    float value = inactive;
    for (int p = first; p <= last; ++p) {
        int count = self->count;
        for (int i = 0; i < count; ++i) {
            Gesture* gesture = self->gestures[(unsigned short)i];
            if (gesture->name.text != key.text) continue;
            switch (flags) {
            case 0xA0000023:
                if (mask) {
                    FilterMotion(self, self->remotes[p], mask);
                    value = self->gestures[(unsigned short)i]->Sample(&self->filtered, true);
                } else value = gesture->Sample(self->remotes[p], true);
                break;
            case 0xA0000024:
                if (mask) {
                    FilterMotion(self, self->extensions[p], mask);
                    value = self->gestures[(unsigned short)i]->Sample(&self->filtered, false);
                } else value = gesture->Sample(self->extensions[p], false);
                break;
            }
        }
        if (value > Cutoff(self)) return value;
    }
    return zero;
}
#endif

#ifdef RANGE_InputResetChannel
void ResetChannel(MotionManager* self, int player, bool remote) {
    if (remote) self->remotes[player]->Clear();
    else self->extensions[player]->Clear();
}
#endif

#ifdef RANGE_InputSetButtonMask
void SetButtonMask(MotionManager* self, unsigned buttons, int player) {
    self->buttons[player] = buttons;
}
#endif

#ifdef RANGE_InputRecordMotion
void RecordMotion(void*, void*, int player, int count, MotionReading* readings) {
    for (int i = count - 1; i >= 0; --i) {
        if (remoteTimer[player] > 0) --remoteTimer[player];
        if (extensionTimer[player] > 0) --extensionTimer[player];
        Motion sample;
        sample.x = readings[i].x;
        sample.y = readings[i].y;
        sample.z = readings[i].z;
        if (sample.z > half) remoteTimer[player] = 100;
        sample.buttons = remoteManager->buttons[0];
        remoteManager->remotes[player]->Push(sample);
        sample.x = readings[i].extX;
        sample.y = readings[i].extY;
        sample.z = readings[i].extZ;
        if (sample.z > half) extensionTimer[player] = 100;
        sample.buttons = remoteManager->buttons[0];
        remoteManager->extensions[player]->Push(sample);
    }
}
#endif

#ifdef RANGE_InputInitBinding
Binding* InitBinding(Binding* self) {
    self->name.text = emptyName;
    return self;
}
#endif

#ifdef RANGE_InputAddBinding
void AddBinding(InputEvent* self, int player, int flags, int mapping, bool inverted) {
    self->bindings[self->count].flags = flags;
    self->bindings[self->count].player = player;
    self->bindings[self->count].mapping = mapping;
    self->bindings[self->count].inverted = inverted;
    self->bindings[self->count].held = false;
    ++self->count;
}
#endif

#ifdef RANGE_InputGetBinding
Binding* GetBinding(InputEvent* self, unsigned i) { return &self->bindings[i]; }
#endif

#ifdef RANGE_InputHasInput
bool HasInput() { return inputManager != 0; }
#endif

#ifdef RANGE_InputGetInput
InputManager* GetInput() {
    if (!inputManager) {
        unsigned tag = 0;
        void* storage = NiNewObject(sizeof(InputManager), &tag);
        if (storage) storage = InitManager(storage);
        inputManager = static_cast<InputManager*>(storage);
    }
    return inputManager;
}
#endif

#ifdef RANGE_InputInitFeedback
PlayerFeedback* InitFeedback(PlayerFeedback* self) {
    self->remaining = zero;
    self->first = 0;
    self->size = 0;
    self->unknown0C = 0;
    self->unknown10 = 0;
    self->enabled = false;
    self->active = false;
    self->channels[0].Init(feedbackTable, emptyName);
    self->channels[1].Init(feedbackTable, emptyName);
    return self;
}
#endif

#ifdef RANGE_InputLoadInput
bool LoadInput(InputManager* self, const char* file) {
    Error error;
    return ParseFile(self, file, &error);
}
#endif

#ifdef RANGE_InputPrioritizeCombos
void PrioritizeCombos(InputManager* self) {
    for (int i = 0; i < self->count; ++i) {
        Action* action = self->contexts[(unsigned short)i];
        for (int j = 0; j < action->eventCount; ++j) {
            if (GetMapping(action->events[(unsigned short)j]) == 3) continue;
            int k = j + 1;
            for (; k < action->eventCount; ++k) {
                if (GetMapping(action->events[(unsigned short)k]) == 3) {
                    InputEvent* temp = action->events[(unsigned short)j];
                    action->events[(unsigned short)j] = action->events[(unsigned short)k];
                    action->events[(unsigned short)k] = temp;
                    break;
                }
            }
            if (k == action->eventCount) break;
        }
    }
}
#endif

#ifdef RANGE_InputNewContext
bool NewContext(InputManager* self, const Name& name) {
    if (FindAction(self, name)) return false;
    Action* action;
    unsigned tag = 0;
    void* storage = NiNewObject(sizeof(Action), &tag);
    if (storage) storage = InitAction(storage, name);
    action = static_cast<Action*>(storage);
    InsertAction(&self->contexts, self->count, action);
    return true;
}
#endif

#ifdef RANGE_InputSwitchContext
void SwitchContext(InputManager* self) {
    if (self->pending.text == self->context.text) return;
    Action* previous = FindAction(self, self->context);
    if (previous) {
        for (int i = 0; i < previous->count; ++i) {
            Listener* listener = previous->listeners[(unsigned short)i];
            if (listener) listener->Leave(self->pending, self->context);
        }
    }
    CopyInternedName(&self->context, self->pending);
    Action* current = FindAction(self, self->pending);
    for (int i = 0; i < current->count; ++i) {
        Listener* listener = current->listeners[(unsigned short)i];
        if (listener) listener->Enter(self->pending, self->context);
    }
    ResetDevices(self);
}
#endif

#ifdef RANGE_InputHasAction
bool HasAction(InputManager* self, const Name& context, const Name& key) {
    Action* action = FindContext(self, context);
    for (int i = 0; i < action->eventCount; ++i)
        if (GetActionId(action->events[(unsigned short)i]).text == key.text) return true;
    return false;
}
#endif

}

extern "C" {
#ifdef RANGE_InputGetDuration
float GetDuration(InputManager* self, int flags, int player) {
    if (flags & 0x04000000) {
        if (GetDevices(self)->keyboard) return zero;
    } else if (flags & 0x08000000) {
        if (flags & 0x01000000) {
            AnalogDevice* device = GetDevices(self)->analog;
            if (device) {
                int index = GetControl(self, flags);
                if (index >= 8) return inactive;
                if (device->controls[index].time < zero) return inactive;
                return GetTime() - device->controls[index].time;
            }
        }
    } else if ((flags & 0x20000000) || (flags & 0x10000000) || (flags & 0x40000000)) {
        int start, end;
        if (PlayerRange(self, flags, player, start, end)) {
            for (int i = start; i < end; ++i) {
                Controller* controller = GetDevices(self)->Get(i);
                if (controller) return GetControlValue(self, controller, flags);
            }
        }
    }
    return inactive;
}
#endif

}
