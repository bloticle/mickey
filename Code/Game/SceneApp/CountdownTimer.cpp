#include "Movie.h"
#include "Scripting/ScriptArgs.h"

struct CountdownTimer {
    char unknown00[8];
    unsigned display;
    unsigned minutes, seconds;
    float remaining, midSfx, lateSfx;
    unsigned char running, option, active;
};
struct TimerConstants {
    float zero;
    char unknown04[0x48];
    float minimum, maximum;
};
struct Setting {
    char unknown00[0x1C];
    float value;
};

extern "C" {
extern int expectedArgs;
extern CountdownTimer* timer;
extern void* settings;
extern const TimerConstants constants[];
extern const float zero, negativeOne;
Setting* GetSetting(void*, const char*, const char*, float, float);
void ShowDisplay(CountdownTimer*);
void SuspendDisplay(CountdownTimer*);
void ResumeDisplay(CountdownTimer*, unsigned);
void AppendUnsigned(Message*, unsigned);
void PushFloat(ScriptArgs*, float);
void PushString(ScriptArgs*, const char*);
void StartTimer(CountdownTimer*, float, float, float, bool);
void StopTimer(CountdownTimer*);
void PauseTimer(CountdownTimer*);
void UnpauseTimer(CountdownTimer*);
void CloseTimer(CountdownTimer*);
void AddTime(CountdownTimer*, float);
void SetTime(CountdownTimer*, float);
float GetTime(CountdownTimer*);

#ifdef RANGE_ActivateTimer
void ActivateTimer(CountdownTimer* self) {
    self->active = 1;
    self->running = 1;
    ShowDisplay(self);
}
#endif
// Pending at .text+0x2112B8. The movie call still differs in register allocation.
#ifdef RANGE_CloseTimer
void CloseTimer(CountdownTimer* self) {
    self->active = 0;
    self->running = 0;
    CallMovie(ui, "Close", "Menu", "Timer");
}
#endif
#ifdef RANGE_DismissTimer
void DismissTimer(CountdownTimer* self) {
    CloseTimer(self);
}
#endif
#ifdef RANGE_AddTime
void AddTime(CountdownTimer* self, float time) {
    self->remaining += time;
}
#endif
#ifdef RANGE_SetTime
void SetTime(CountdownTimer* self, float time) {
    self->remaining = time;
}
#endif
#ifdef RANGE_GetTime
float GetTime(CountdownTimer* self) {
    return self->remaining;
}
#endif

#ifdef RANGE_StartTimer
void StartTimer(CountdownTimer* self, float time, float mid, float late, bool option) {
    const TimerConstants* limits = constants;
    self->option = option;
    CallMovie(ui, "Open", "Menu", "Timer");
    self->minutes = 0;
    self->seconds = 0;
    self->remaining = time;
    if (mid < limits->zero)
        self->midSfx = GetSetting(settings, "TimerMidSFX", "10.0", limits->minimum, limits->maximum)->value;
    if (late < limits->zero)
        self->lateSfx = GetSetting(settings, "TimerLateSFX", "5.0", limits->minimum, limits->maximum)->value;
}
#endif

#ifdef RANGE_PauseTimer
void PauseTimer(CountdownTimer* self) {
    if (self->active) {
        self->running = 0;
        SuspendDisplay(self);
    }
}
#endif
#ifdef RANGE_UnpauseTimer
void UnpauseTimer(CountdownTimer* self) {
    if (self->active) {
        self->running = 1;
        ResumeDisplay(self, self->display);
    }
}
#endif
#ifdef RANGE_StopTimer
void StopTimer(CountdownTimer* self) {
    CallMovie(ui, "TimerCommand", "Hide", "");
    self->remaining = zero;
    self->running = 0;
}
#endif

inline Message& AddUnsigned(Message& message, unsigned value) {
    if (message.full) return message;
    AppendUnsigned(&message, value);
    return message;
}

#ifdef RANGE_Script_TimerStart
int Script_TimerStart(ScriptState* state) {
    ScriptArgs args = {state};
    unsigned supplied = Count(&args);
    if (supplied < 1) {
        Message message;
        InitMessage(&message, message.text, sizeof(message.text),
                    "Too few arguments passed to %s - got %d, needed %d");
        Message& named = AddName(message, "ScriptTimerStart");
        Message& actual = AddUnsigned(named, supplied);
        Message& complete = AddNumber(actual, expectedArgs);
        ScriptError(&args, GetMessage(&complete));
        ReleaseMessage(&message, 0);
    }
    float time = zero, mid = negativeOne, late = negativeOne;
    bool option = true;
    int count = Count(&args);
    if (count > 3) {
        option = true;
        PopBool(&args, option);
    }
    if (count > 2) {
        late = negativeOne;
        PopFloat(&args, late);
    }
    if (count > 1) {
        mid = negativeOne;
        PopFloat(&args, mid);
    }
    if (count > 0) {
        time = zero;
        PopFloat(&args, time);
    }
    StartTimer(timer, time, mid, late, option);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

// Script entry points

#ifdef RANGE_Script_TimerAddTime
int Script_TimerAddTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptTimerAddTime", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    float value;
    PopFloat(&args, value);
    AddTime(timer, value);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_TimerSetTime
int Script_TimerSetTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptTimerSetTime", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    float value;
    PopFloat(&args, value);
    SetTime(timer, value);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_TimerGetTime
int Script_TimerGetTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "ScriptTimerGetTime", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    PushFloat(&args, GetTime(timer));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_TimerGetState
int Script_TimerGetState(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "ScriptTimerGetState", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    if (GetTime(timer) > zero) {
        PushString(&args, "Ticking");
        ReleaseArgs(&args, -1);
        return 1;
    }
    PushString(&args, "Expired");
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_TimerPause
int Script_TimerPause(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "ScriptTimerPause", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    PauseTimer(timer);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_TimerUnpause
int Script_TimerUnpause(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "ScriptTimerUnpause", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    UnpauseTimer(timer);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_TimerStop
int Script_TimerStop(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "ScriptTimerStop", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    StopTimer(timer);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
