#include "Components/Dispatch.h"
#include "Scripting/ScriptContext.h"

struct State : Unresolved<8, 0x20> {
    virtual void Configure(const void*);
    virtual void Unknown24();
    virtual bool Enter();
    virtual void OnMessage(const char*, void*);
    virtual void HandleEvent(ScriptEvent*);
    virtual void Command(const Name&, const Name&, float, float);
};

struct StateMachine {
    virtual void Unknown08();
    virtual void Unknown0C();
    virtual void Update(int*);
    virtual void Switch(int, int*);
    virtual int Current();
    virtual void Unknown1C();
    virtual State* Get(int);
};
struct MachineStorage : StateMachine {
    char unknown04[0x30];
};
struct GameSettings {
    bool first, second;
    int firstValue, secondValue;
};
struct PlayTimer {
    virtual void Reset(float);
    virtual double Elapsed();
    int reserved;
    unsigned long long start;
};
struct GameState {
    char unknown00[0x10];
    MachineStorage machine;
    int previous;
    int unknown48;
    int immediate;
    Name* inputContexts;
    int unknown54;
    Name map;
    Name area;
    bool hudVisible;
    char unknown61[2];
    bool keepInputContext;
    bool ignoreLotCheck;
    bool tickets;
    char unknown66[2];
    GameSettings settings, defaults;
    int playTime;
    char unknown84[4];
    bool hudLocked;
    bool hud2D;
    char unknown8A[6];
    PlayTimer timer;
    bool waitingForCheckpoint;
    int checkpoint;
    bool reticles;
    Name movie;
    bool firstMovieFlag, secondMovieFlag;
};
struct MovieOptions {
    const char* path;
    bool first;
    bool second;
};
struct SequenceOptions {
    Name sequence;
    bool flag;
    Name name;
};

extern "C" {
extern void* ui;
void CallMovie(void*, const char*, const char*, const char*);
extern const float zero;
void SwitchStateImmediate(GameState*, int);
void SwitchState(GameState*, int);
void SetIgnoreLotCheck(GameState*, bool);
void DestroyName(Name*, int);

#ifdef RANGE_StateOptions
void ConfigureState11(GameState* self, const void* options) {
    self->machine.Get(11)->Configure(options);
}
#endif

#ifdef RANGE_StateEvents
void SendStateEvent(GameState*) {
    ScriptEvent event;
    event.dispatch = eventTable;
    event.type = 0x9B;
    event.instigator = 0;
    event.activator = 0;
    SendEvent(directory, &event, 0);
}

void ConfigureState8(GameState* self, const void* options) {
    self->machine.Get(8)->Configure(options);
}

void ConfigureStateA00F(GameState* self, const void* options) {
    self->machine.Get(0xA00F)->Configure(options);
}
#endif

#ifdef RANGE_StateMap
ReturnedName GetMapName(GameState* self) {
    RetainName(&self->map);
    return ReturnedName(self->map.text);
}
ReturnedName GetMapArea(GameState* self) {
    RetainName(&self->area);
    return ReturnedName(self->area.text);
}
#endif

#ifdef RANGE_StateMovie
void PlayMovie(GameState* self, const char* path, bool first, bool second) {
    MovieOptions options;
    options.path = path;
    options.first = first;
    options.second = second;
    self->machine.Get(1)->Configure(&options);
    SwitchState(self, 1);
}
#endif

#ifdef RANGE_StateExitTurret
void UnuseTurret(GameState* self, float time) {
    State* state = self->machine.Get(2);
    Name turret = {Intern("Turret")};
    Name command = {Intern("ForceExit")};
    state->Command(turret, command, time, zero);
    ReleaseName(&command);
    ReleaseName(&turret);
}
#endif

#ifdef RANGE_StatePause
void SetPauseObjectives(GameState*, const Name& text) {
    CallMovie(ui, "PauseMenuObjective", "", text.text);
}
#endif

#ifdef RANGE_StateSequence
void StartSequence(GameState* self, const Name& sequence, bool flag, bool ignore, const Name& name) {
    SequenceOptions options;
    options.name.text = emptyName;
    options.sequence = sequence;
    options.flag = flag;
    CopyInternedName(&options.name, name);
    SetIgnoreLotCheck(self, ignore);
    self->machine.Get(3)->Configure(&options);
    if (self->immediate != 3) SwitchStateImmediate(self, 3);
    DestroyName(&options.name, -1);
}
#endif

#ifdef RANGE_StateSwitch
void SwitchStateImmediate(GameState* self, int id) {
    State* state = self->machine.Get(id);
    // A missing state still records the requested ID.
    if (!state || (state && state->Enter())) self->immediate = id;
}
void SwitchState(GameState* self, int id) {
    self->machine.Switch(id, &self->previous);
}
#endif

#ifdef RANGE_StateMessages
bool HasNoImmediateState(GameState* self) {
    return self->immediate == -1;
}
void OnStateMessage(GameState* self, const char* message, void* data) {
    if (CompareNames(message, "CheckpointFinished") == 0) {
        self->waitingForCheckpoint = false;
    } else {
        self->machine.Get(self->machine.Current())->OnMessage(message, data);
    }
}
void SendStateMessage(GameState* self, int id, const char* message, void* data) {
    self->machine.Get(id)->OnMessage(message, data);
}
#endif

#ifdef RANGE_StateTime
int GetPlayTime(GameState* self) {
    if (self->timer.start) self->playTime += (int)self->timer.Elapsed();
    self->timer.Reset(zero);
    return self->playTime;
}
void SetPlayTime(GameState* self, int time) {
    self->playTime = time;
    self->timer.Reset(zero);
}
#endif

void ApplySettings(GameState*);

#ifdef RANGE_StateResetSettings
void ResetGameSettings(GameState* self) {
    self->settings = self->defaults;
    ApplySettings(self);
}
#endif

#ifdef RANGE_StateSummary
bool InLevelSummaryScreen(GameState* self) {
    return self->machine.Current() == 0xA012;
}
#endif

#ifdef RANGE_StateResetHud
void ResetHud(GameState* self) {
    CallMovie(ui, "ResetHud", "Ammo", "");
    State* state = self->machine.Get(0xA00F);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.instigator = 0;
    event.activator = 0;
    event.type = 0x8035;
    state->HandleEvent(&event);
}
#endif

#ifdef RANGE_StateCommand
void SendCurrentCommand(GameState* self, const Name& target, const Name& command, float value, float duration) {
    self->machine.Get(self->machine.Current())->Command(target, command, value, duration);
}
#endif

#ifdef RANGE_StateHud
void CallHud(void*, const char*);
void* GetInput();
void EnableReticles(void*, bool);
void CallInt(void*, const char*, const char*, int);
void CallBool(void*, const char*, const char*, bool);

void SetReticlesVisible(GameState* self, bool visible) {
    self->reticles = visible;
    if (visible) {
        CallHud(ui, "ShowReticles");
        EnableReticles(GetInput(), true);
    } else {
        CallHud(ui, "HideReticles");
        EnableReticles(GetInput(), false);
    }
}
void ShowCheckpoint(GameState* self) {
    CallInt(ui, "ShowCheckpoint", "", self->checkpoint);
    self->waitingForCheckpoint = true;
}
void SetCheckpointVisible(GameState* self, bool visible) {
    CallBool(ui, "SetCheckpointVisible", "", visible);
    self->waitingForCheckpoint = visible;
}
#endif

#ifdef RANGE_StateMovieData
void SetTempMovieData(GameState* self, const Name& movie, bool first, bool second) {
    CopyInternedName(&self->movie, movie);
    self->firstMovieFlag = first;
    self->secondMovieFlag = second;
}
#endif
#ifdef RANGE_StateMoviePath
extern GameState* gameState;
void FormatText(char*, unsigned, const char*, ...);
void PlayMovie(GameState*, const char*, bool, bool);
void PlayTempMovie(GameState* self) {
    char path[256];
    FormatText(path, sizeof(path), "Movies/%s", self->movie.text);
    PlayMovie(gameState, path, self->firstMovieFlag, self->secondMovieFlag);
}
#endif

#ifdef RANGE_StateTicket
bool IsVisible(GameState*);
bool BlockTicketHud(GameState*);
bool TicketVisible(GameState* self) {
    bool visible = false;
    if (self->tickets && (IsVisible(self) || !BlockTicketHud(self))) visible = true;
    return visible;
}
#endif
#ifdef RANGE_StateSubscribe
struct StateRoot { virtual void Destroy() = 0; };
struct Listener { virtual void OnEvent() = 0; };
struct StateSubscriber : StateRoot, Listener {};
void RegisterEvent(EntityDirectory*, ScriptEvent*, Listener*);
void RegisterPlayerEvents(StateSubscriber* self) {
    ScriptEvent event;
    event.dispatch = eventTable;
    event.instigator = 0;
    event.activator = 0;
    event.type = 0x10;
    event.instigator = world->player.id;
    RegisterEvent(directory, &event, self);
    event.type = 0x11;
    RegisterEvent(directory, &event, self);
    event.type = 0x72;
    RegisterEvent(directory, &event, self);
    event.type = 0x33;
    RegisterEvent(directory, &event, self);
}
#endif

#ifdef RANGE_StateVisibility
extern void* overlay;
void ClearOverlay(void*);
void CallHud(void*, const char*);
bool SetHudVisible(GameState* self, bool visible, bool clear) {
    bool previous = self->hudVisible;
    if (!self->hudLocked) {
        self->hudVisible = visible;
        if (visible) {
            if (self->hud2D) CallHud(ui, "ShowHudFor2D");
            else CallHud(ui, "ShowHud");
        } else {
            if (clear) ClearOverlay(overlay);
            if (self->hud2D) CallHud(ui, "HideHudFor2D");
            else CallHud(ui, "HideHud");
        }
    }
    return previous;
}
#endif

#ifdef RANGE_StateSequenceScript
extern GameState* gameState;
extern int minimumArgs;
void StartSequence(GameState*, const Name&, bool, bool, const Name&);
int Script_StartSequence(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 2, "Call_StartSequence", minimumArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    Handle owner;
    Name sequence = {emptyName};
    bool flag = true;
    bool ignore = false;
    Name name = {emptyName};
    int count = Count(&args);
    if (count > 4) PopName(&args, name);
    if (count > 3) {
        ignore = false;
        PopBool(&args, ignore);
    }
    if (count > 2) {
        flag = true;
        PopBool(&args, flag);
    }
    if (count > 1) PopName(&args, sequence);
    if (count > 0) PopHandle(&args, owner);
    StartSequence(gameState, sequence, flag, ignore, name);
    ReleaseName(&name);
    ReleaseName(&sequence);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
