struct CountdownTimer {
    const void* dispatch;
    const void* base;
    int phase;
    int minutes, seconds;
    float remaining, midSfx, lateSfx;
    unsigned char running, audio, active;
};
#ifdef TIMER_FEEDBACK
#include "Entities/EntityLookup.h"
#include "Name.h"

struct TimerSounds {
    char unknown00[0x1B4];
    wchar_t stopNormal[32], stopMid[29], stopLate[30];
    wchar_t playNormal[32], playMid[29], playLate[30], timeout[25];
} __attribute__((aligned(4)));
struct Clock { char unknown00[0x44]; float delta; };
struct Setting { char unknown00[0x1C]; float value; };

extern "C" {
extern const char timerTable[];
extern const float zero, lower, upper;
extern void* settings;
extern void* menuManager;
extern TimerSounds sounds;
extern Clock* gameTime;
void InitBase(CountdownTimer*);
Setting* GetSetting(void*, const char*, const char*, float, float);
void RegisterMenu(void*, Name&, CountdownTimer*);
void RegisterTimer(CountdownTimer*);
void SendCommand(void*, const char*, const char*, const char*);
void PlaySound(const wchar_t*, EntityView*, int, int);
int Format(char*, int, const char*, ...);
int strcmp(const char*, const char*);
void StopTicking(CountdownTimer*);
void StartTicking(CountdownTimer*, int);
void DisplayTimer(CountdownTimer*);
void Expire(CountdownTimer*);
void OpenTimer(CountdownTimer*);
void CloseTimer(CountdownTimer*);

#ifdef RANGE_WiiInitTimer
CountdownTimer* InitTimer(CountdownTimer* self) {
    InitBase(self);
    self->base = timerTable;
    self->dispatch = timerTable + 8;
    self->remaining = zero;
    self->running = false;
    self->audio = true;
    self->active = false;
    return self;
}
#endif

#ifdef RANGE_WiiLoadTimer
void LoadTimer(CountdownTimer* self) {
    RegisterTimer(self);
    self->midSfx = GetSetting(settings, "TimerMidSFX", "10.0", lower, upper)->value;
    self->lateSfx = GetSetting(settings, "TimerLateSFX", "5.0", lower, upper)->value;
}
#endif

#ifdef RANGE_WiiRegisterTimer
void RegisterTimer(CountdownTimer* self) {
    Name key = {Intern("Timer")};
    RegisterMenu(menuManager, key, self);
    ReleaseName(&key);
}
#endif

inline EntityView* PlayerEntity() {
    Handle player = world->player;
    return ResolveEntity(player);
}

#ifdef RANGE_WiiStopTicking
void StopTicking(CountdownTimer* self) {
    EntityView* player = PlayerEntity();
    switch (self->phase) {
    case 1: PlaySound(sounds.stopNormal, player, 0, 0); break;
    case 2: PlaySound(sounds.stopMid, player, 0, 0); break;
    case 3: PlaySound(sounds.stopLate, player, 0, 0); break;
    }
}
#endif

#ifdef RANGE_WiiStartTicking
void StartTicking(CountdownTimer* self, int phase) {
    if (self->audio) {
        EntityView* player = PlayerEntity();
        self->phase = phase;
        switch (phase) {
        case 1: PlaySound(sounds.playNormal, player, 0, 0); break;
        case 2: PlaySound(sounds.playMid, player, 0, 0); break;
        case 3: PlaySound(sounds.playLate, player, 0, 0); break;
        case 4: PlaySound(sounds.timeout, player, 0, 0); break;
        }
    }
}
#endif

#ifdef RANGE_WiiDisplayTimer
void DisplayTimer(CountdownTimer* self) {
    int minutes = (int)self->remaining / 60;
    int seconds = (int)self->remaining % 60;
    if (self->seconds != seconds) {
        self->minutes = minutes;
        self->seconds = seconds;
        char text[8];
        if (seconds < 10) Format(text, sizeof(text), "*%i:0%i", minutes, seconds);
        else Format(text, sizeof(text), "*%i:%i", minutes, seconds);
        SendCommand(menuManager, "TimerCommand", "Update", text);
    }
}
#endif

#ifdef RANGE_WiiUpdateTimer
inline void ChangePhase(CountdownTimer* self, int phase) {
    if (self->phase != phase) {
        StopTicking(self);
        StartTicking(self, phase);
    }
}
void UpdateTimer(CountdownTimer* self) {
    float dt = gameTime->delta;
    if (self->running && dt > zero) {
        self->remaining -= dt;
        if (self->remaining > self->midSfx) ChangePhase(self, 1);
        else if (self->remaining > self->lateSfx) ChangePhase(self, 2);
        else if (self->remaining > zero) ChangePhase(self, 3);
        else if (self->phase != 4) {
            StopTicking(self);
            StartTicking(self, 4);
            Expire(self);
        }
        DisplayTimer(self);
    }
}
#endif

#ifdef RANGE_WiiTimerCommand
void TimerCommand(CountdownTimer* self, const char* menu, const char* command) {
    if (strcmp("Timer", menu) == 0) {
        if (strcmp("Open", command) == 0) OpenTimer(self);
        else if (strcmp("Init", command) == 0) DisplayTimer(self);
        else if (strcmp("Close", command) == 0) {
            EntityView* player = PlayerEntity();
            CloseTimer(self);
            PlaySound(sounds.stopLate, player, 0, 0);
            PlaySound(sounds.stopMid, player, 0, 0);
            PlaySound(sounds.stopNormal, player, 0, 0);
        }
    }
}
#endif
}
#else
#include "Movie.h"
#include "Scripting/ScriptArgs.h"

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
    self->audio = option;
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
        ResumeDisplay(self, self->phase);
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

#ifdef RANGE_Script_TimerStart
int Script_TimerStart(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, "ScriptTimerStart", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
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
#endif
