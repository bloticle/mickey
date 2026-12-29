#include "Scripting/ScriptArgs.h"
#include "InputManager.h"

extern "C" {
extern const float zero, threshold;
extern MotionManager* remoteManager;
unsigned GetBindingCount(InputEvent*);
Binding* GetBinding(InputEvent*, unsigned);
int GetEventType(InputEvent*);
Name& GetActionId(InputEvent*);
float GetAxis(InputManager*, int, int);
float GetDuration(InputManager*, int, int);
bool ButtonDown(InputManager*, int, int);
bool ButtonReleased(InputManager*, int, int);
bool PlayerRange(InputManager*, int, int, int&, int&);
bool IsBound(InputManager*, Binding*);
void ClearBinding(InputManager*, InputEvent*);
void SetFeedback(Devices*, bool);
int ControllerStatus(Controller*);
InputManager* GetInput();
void Rumble(InputManager*, unsigned, float);

#ifdef RANGE_InputCheckEvent
bool CheckEvent(InputManager* self, InputEvent* event, float&, float&) {
    bool triggered = false;
    unsigned count = GetBindingCount(event);
    for (unsigned i = 0; i < count; ++i) {
        Binding* binding = GetBinding(event, i);
        if (binding->flags & 0x80000000) {
            if (IsBound(self, binding)) triggered = true;
        } else if (GetEventType(event) == 2) {
            triggered = ButtonDown(self, binding->flags, binding->player);
        } else if (GetEventType(event) == 3 || GetEventType(event) == 0) {
            triggered = ButtonReleased(self, binding->flags, binding->player);
            if (triggered && GetEventType(event) == 0) {
                float duration = GetDuration(self, binding->flags, binding->player);
                triggered = duration > zero && duration <= threshold;
            }
        } else if (GetEventType(event) == 1) {
            bool held = GetAxis(self, binding->flags, binding->player) > zero &&
                        GetDuration(self, binding->flags, binding->player) > threshold;
            triggered = held && !binding->held;
            binding->held = held;
        }
        if (triggered) break;
    }
    return triggered;
}
#endif

#ifdef RANGE_InputIsBound
bool IsBound(InputManager* self, Binding* binding) {
    int start, end;
    PlayerRange(self, binding->flags, binding->player, start, end);
    for (int i = start; i < end; ++i) {
        for (int j = 0; j < 2; ++j)
            if (binding->name.text == self->players[i].channels[j].name.text &&
                binding->flags == self->flags[j]) return true;
    }
    return false;
}
#endif

#ifdef RANGE_InputInvoke
void Invoke(InputManager* self, Action* action, InputEvent* event, float value, float time) {
    GetEventType(event);
    for (int i = 0; i < action->count; ++i) {
        Listener* listener = action->listeners[(unsigned short)i];
        if (listener && listener->Invoke(action, GetActionId(event), value, time))
            ClearBinding(self, event);
    }
}
#endif

#ifdef RANGE_InputPlayerRange
bool PlayerRange(InputManager*, int flags, int player, int& start, int& end) {
    if (player == 4) {
        start = 0;
        end = 4;
        if (flags & 0x10000000) {
            start = 4;
            end = 4;
        } else if (flags & 0x20000000) end = 4;
    } else {
        start = player;
        end = player + 1;
        if (flags & 0x10000000) {
            start += 4;
            end += 4;
        }
    }
    return true;
}
#endif

#ifdef RANGE_InputGetStatus
int GetStatus(InputManager* self, unsigned player) {
    Controller* c = self->devices->Find(player);
    if (c && c->status == 0) return ControllerStatus(c);
    return 0;
}
#endif

#ifdef RANGE_InputEnableAction
void EnableAction(InputManager* self, int index, bool active) {
    if (!self->actions[(unsigned short)index].enabled) {
        self->actions[(unsigned short)index].enabled = true;
        self->actions[(unsigned short)index].first = 0;
        self->actions[(unsigned short)index].size = 0;
    }
    self->actions[(unsigned short)index].active = active;
}
#endif

#ifdef RANGE_InputDisableAction
void DisableAction(InputManager* self, int index) {
    self->actions[(unsigned short)index].enabled = false;
    self->actions[(unsigned short)index].active = false;
}
#endif

#ifdef RANGE_InputOverrideFeedback
void OverrideFeedback(InputManager* self, bool enabled) {
    self->overrideFeedback = enabled;
    if (!enabled) enabled = self->feedback;
    SetFeedback(self->devices, enabled);
}
#endif

#ifdef RANGE_InputUpdateFeedback
void UpdateFeedback(InputManager* self, bool enabled) {
    if (!self->overrideFeedback) SetFeedback(self->devices, enabled);
    self->feedback = enabled;
}
#endif

#ifdef RANGE_InputScript_Rumble
extern int expectedArgs;
int Script_Rumble(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 2, "ScriptRumble", expectedArgs, "Too few arguments passed to %s - got %d, needed %d");
    Handle owner;
    float duration = zero;
    int player = 0;
    int count = Count(&args);
    if (count > 2) {
        player = 0;
        PopInt(&args, player);
    }
    if (count > 1) {
        duration = zero;
        PopFloat(&args, duration);
    }
    if (count > 0) PopHandle(&args, owner);
    Rumble(GetInput(), player, duration);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

struct ParseError {
    int line, column;
    const char* message;
    const char* detail;
};
struct Section {
    char unknown00[4];
    int line, column;
    char unknown0C[0x14];
    char* name;
};
const char* GetAttribute(Section*, const char*);
int ReadFormat(const char*, const char*, ...);
bool RecordError(Section*, const char*, const char*, ParseError*);

#ifdef RANGE_InputRecordError
bool RecordError(Section* self, const char* message, const char* detail, ParseError* error) {
    error->line = self->line + 1;
    error->column = self->column + 1;
    error->message = message;
    error->detail = detail;
    return false;
}
#endif

#ifdef RANGE_InputReadAttribute
bool ReadAttribute(Section* self, const char* name, const char** out, ParseError* error) {
    const char* value = GetAttribute(self, name);
    if (!value) return RecordError(self, "Missing attribute:", name, error);
    *out = value;
    return true;
}
#endif

#ifdef RANGE_InputReadFloat
bool ReadFloat(Section* self, const char* name, float* out, ParseError* error) {
    const char* value = GetAttribute(self, name);
    if (!value) return RecordError(self, "Missing attribute:", name, error);
    ReadFormat(value, "%f", out);
    return true;
}
#endif

#ifdef RANGE_InputInitShake
struct Samples { float* values; unsigned short count, capacity; };
struct Shake {
    const void* table;
    Name name;
    bool vertical, horizontal;
    float sensitivity;
    int first, second, minSamples;
    Samples x, y;
};
struct Setting { char unknown00[0x1C]; float value; };
extern void* settings;
extern const float minimum, maximum;
extern const char shakeTable[];
Setting* GetSetting(void*, const char*, const char*, float, float);
Shake* InitShake(Shake* self, bool vertical, bool horizontal, float sensitivity, int first, int second) {
    self->name.text = emptyName;
    self->table = shakeTable;
    self->sensitivity = sensitivity;
    self->vertical = vertical;
    self->horizontal = horizontal;
    self->first = first;
    self->second = second;
    self->x.values = 0;
    self->x.count = 0;
    self->x.capacity = 0;
    self->y.values = 0;
    self->y.count = 0;
    self->y.capacity = 0;
    self->minSamples = GetSetting(settings, "Shake_MinSamplesBetween", "7", minimum, maximum)->value;
    return self;
}
#endif
}

extern "C" {
struct Timer { char unknown00[0x48]; float interval; };
extern Timer* timer;
extern const float defaultInterval, inactive, one;
void StopRumble(InputManager*, unsigned);
void Update(InputManager*, float);
void UpdatePlayers(InputManager*, float);
Action* FindAction(InputManager*, const Name&);
bool RefreshBindings(InputManager*);
int GetMapping(InputEvent*);
bool CheckAxis(InputManager*, InputEvent*, float&, float&);
bool CheckBindings(InputManager*, InputEvent*, float&, float&);
bool CheckEvent(InputManager*, InputEvent*, float&, float&);
void Invoke(InputManager*, Action*, InputEvent*, float, float);
Devices* GetDevices(InputManager*);
void SetMotor(Controller*, int, float, bool);
int GetControl(InputManager*, int);
float SampleControl(Controller*, int);
double pow(double, double);

#ifdef RANGE_InputGetControlValue
float GetControlValue(InputManager* self, Controller* controller, int flags) {
    if (flags & 0x01000000) return SampleControl(controller, GetControl(self, flags));
    return inactive;
}
#endif

#ifdef RANGE_InputNormalize
void Normalize(InputManager*, float& value, float min, float max, float exponent) {
    float scale = one / (max - min);
    bool negative = value < zero;
    if (negative) value = -value;
    value -= min;
    value *= scale;
    value = pow(value, exponent);
    float clamped = value > zero ? value : zero;
    value = clamped < one ? clamped : one;
    if (negative) value = -value;
}
#endif

#ifdef RANGE_InputStopRumble
void StopRumble(InputManager* self, unsigned player) {
    Devices* devices = GetDevices(self);
    if (devices) {
        Controller* c = player < 4 ? devices->controllers[player] : 0;
        if (c) SetMotor(c, 0, zero, true);
    }
    self->actions[(unsigned short)player].remaining = zero;
}
#endif

#ifdef RANGE_InputStopAllRumble
void StopAllRumble(InputManager* self) {
    for (int i = 0; i < 4; ++i) StopRumble(self, i);
}
#endif

#ifdef RANGE_InputReset
void Reset(InputManager* self) {
    for (int i = 0; i < 4; ++i) self->actions[i].remaining = zero;
    Update(self, defaultInterval);
}
#endif

#ifdef RANGE_InputUpdate
void Update(InputManager* self, float interval) {
    if (interval < zero) interval = timer->interval;
    UpdatePlayers(self, interval);
    Action* action = FindAction(self, self->context);
    if (action) {
        RefreshBindings(self);
        for (int i = 0; i < action->eventCount; ++i) {
            InputEvent* event = action->events[(unsigned short)i];
            float x = zero, y = zero;
            if (GetEventType(event) == 4) {
                if (CheckAxis(self, event, x, y)) Invoke(self, action, event, x, y);
            } else if (GetMapping(event) == 3) {
                if (CheckBindings(self, event, x, y)) Invoke(self, action, event, x, y);
            } else if (CheckEvent(self, event, x, y)) Invoke(self, action, event, x, y);
        }
    }
}
#endif
}

extern "C" {
#ifdef RANGE_InputUpdatePlayers
void SetButtonMask(MotionManager*, unsigned, int);
void UpdatePlayers(InputManager* self, float interval) {
    for (int i = 0; i < 4; ++i) {
        self->actions[(unsigned short)i].remaining -= interval;
        if (self->actions[(unsigned short)i].remaining < zero) StopRumble(self, i);
    }
    for (int i = 0; i < 4; ++i) {
        unsigned mask = 0;
        if (GetAxis(self, 0x21000001, i) > zero) mask |= 0x2;
        if (GetAxis(self, 0x21000002, i) > zero) mask |= 0x4;
        if (GetAxis(self, 0x21000003, i) > zero) mask |= 0x8;
        if (GetAxis(self, 0x21000004, i) > zero) mask |= 0x10;
        if (GetAxis(self, 0x21000005, i) > zero) mask |= 0x20;
        if (GetAxis(self, 0x21000006, i) > zero) mask |= 0x40;
        if (GetAxis(self, 0x21000007, i) > zero) mask |= 0x80;
        if (GetAxis(self, 0x21000008, i) > zero) mask |= 0x100;
        if (GetAxis(self, 0x21000009, i) > zero) mask |= 0x200;
        if (GetAxis(self, 0x21000010, i) > zero) mask |= 0x10000;
        if (GetAxis(self, 0x21000011, i) > zero) mask |= 0x20000;
        if (GetAxis(self, 0x21000012, i) > zero) mask |= 0x40000;
        if (GetAxis(self, 0x21000013, i) > zero) mask |= 0x80000;
        SetButtonMask(remoteManager, mask, i);
    }
}
#endif

#ifdef RANGE_InputRefreshBindings
float SampleBinding(MotionManager*, const Name&, int, int, unsigned);
float Cutoff(MotionManager*);
void CopyName(Name*, Name*);
inline void ResetName(Name& name) {
    if (name.text) {
        Name old = name;
        name.text = Intern(0);
        ReleaseName(&old);
    }
}
bool RefreshBindings(InputManager* self) {
    float levels[4][2] = {};
    for (int i = 0; i < 4; ++i) {
        ResetName(self->players[i].channels[0].name);
        ResetName(self->players[i].channels[1].name);
    }
    Action* action = FindAction(self, self->context);
    if (!action) return false;
    for (int i = 0; i < action->eventCount; ++i) {
        InputEvent* event = action->events[(unsigned short)i];
        unsigned count = GetBindingCount(event);
        for (unsigned j = 0; j < count; ++j) {
            Binding* binding = GetBinding(event, j);
            if (!(binding->flags & 0x80000000)) continue;
            int start, end;
            PlayerRange(self, binding->flags, binding->player, start, end);
            for (int p = start; p < end; ++p) {
                for (int k = 0; k < 2; ++k) {
                    Binding& current = self->players[p].channels[k];
                    if (binding->name.text != current.name.text && binding->flags == self->flags[k]) {
                        RetainName(&binding->name);
                        Name key = binding->name;
                        float value = SampleBinding(remoteManager, key, binding->flags, binding->player, 0);
                        ReleaseName(&key);
                        if (value > levels[p][k] && value > Cutoff(remoteManager)) {
                            levels[p][k] = value;
                            current.player = binding->player;
                            current.flags = binding->flags;
                            current.mapping = binding->mapping;
                            CopyName(&current.name, &binding->name);
                            current.inverted = binding->inverted;
                            current.held = binding->held;
                        }
                    }
                }
            }
        }
    }
    bool active = false;
    for (int p = 0; p < 4; ++p)
        for (int k = 0; k < 2; ++k)
            if (levels[p][k] > Cutoff(remoteManager)) active = true;
    return active;
}
#endif
}

#ifdef RANGE_InputResetDevices
extern "C" {
void ResetControl(Controller*, unsigned);
void ResetDevices(InputManager* self) {
    AnalogDevice* analog = self->devices->analog;
    if (analog) {
        for (unsigned i = 0; i < 8; ++i) analog->Reset(i);
    }
    for (int i = 0; i < 4; ++i) {
        Devices* devices = self->devices;
        Controller* c = devices->Get(i);
        if (c) {
            for (unsigned j = 0; j < c->controlCount; ++j) ResetControl(c, j);
        }
    }
}
}
#endif
