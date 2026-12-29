#include "Components/Dispatch.h"
#include "Scripting/ScriptContext.h"

struct MenuPrefix { void* dispatch; };
struct EventHandler { void* eventDispatch; };
struct MenuHandler { void* menuDispatch; };
struct MenuNode : Unresolved<8, 0x20> {
    virtual void Configure(const void*) = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual void HandleEvent(ScriptEvent*) = 0;
};
struct MenuMachine {
    virtual void Unknown08();
    virtual void Unknown0C();
    virtual void Update(int*);
    virtual void Switch(int, int*);
    virtual int Current();
    virtual void Unknown1C();
    virtual MenuNode* Get(int);
};
struct MenuStorage : MenuMachine { char unknown04[0x30]; };
struct MenuSettings {
    bool first, second;
    int firstValue, secondValue;
};

struct MenuBase : MenuPrefix, EventHandler, MenuHandler {};
struct Forwarder : Unresolved<8, 0x40, MenuBase> {
    virtual void Forward(int, const char*, const char*) = 0;
};
struct MenuState : Forwarder {
    MenuStorage machine;
    int previous;
    char unknown48[8];
    Name* inputContexts;
    char unknown54[15];
    bool keepInputContext;
    char unknown64[4];
    MenuSettings settings;
};
struct OptionsEvent : ScriptEvent { void* options; };
struct Dialog {
    void* dispatch;
    int kind;
    int choice;
    char unknown0C[4];
    int countdown;
    bool quit, ready;
    unsigned frames;
    int depth;
};
struct Transition {
    int unknown00[2];
    int next;
};
struct ErrorMenu {
    const void* dispatch;
    bool wasPaused;
    bool ready;
    int buttons;
    bool reloaded;
    int previous;
    int result;
};
struct ErrorOptions {
    const char* message;
    const char* accept;
    const char* cancel;
    bool controller;
};
struct ResultEvent : ScriptEvent { int result; };
struct Cutscene {
    void* dispatch;
    int depth;
};

extern "C" {
extern void* ui;
extern void* gameClock;
extern void* effects;
extern Forwarder* gameState;
extern const char errorTable[], resultTable[];
void CallMovie(void*, const char*, const char*, const char*);
void RegisterMenu(void*, const Name&, MenuHandler*);
bool IsPaused(void*);
void SetPaused(void*, bool);
void Suspend();
void PauseAudio();
void Resume();
void Unpause();
void FreezeEffects(void*);
void RestoreEffects(void*);
void Broadcast(EntityDirectory*, ScriptEvent*, int);
MenuNode* GetState(Forwarder*, int);
int CanPause(Forwarder*);
void SwitchImmediate(Forwarder*, int);
void SetHUD(Forwarder*, bool, bool);
void SetReticles(Forwarder*, bool);
int IsLocked(Forwarder*);
bool HUDVisible(Forwarder*);
bool ReticlesVisible(Forwarder*);
int strcmp(const char*, const char*);
void FadeIn(ErrorMenu*);
void FadeOut(ErrorMenu*);

inline bool Matches(const char* a, const char* b) {
    if (a == b) return true;
    if (!b || !a) return false;
    return strcmp(a, b) == 0;
}

inline void RegisterCommand(MenuState* self, const char* label) {
    Name name = {Intern(label)};
    RegisterMenu(ui, name, self);
    ReleaseName(&name);
}

#ifdef RANGE_MenuUIRegisterHandlers
void RegisterHandlers(MenuState* self) {
    RegisterCommand(self, "MainMenuPick");
    RegisterCommand(self, "PauseMenuPick");
    RegisterCommand(self, "OptionsMenuPick");
    RegisterCommand(self, "OptionsMenuSFX");
    RegisterCommand(self, "OptionsMenuMusic");
    RegisterCommand(self, "PaintThinnerMenuPick");
    RegisterCommand(self, "DebugMenuPick");
    RegisterCommand(self, "VendingMenuPick");
    RegisterCommand(self, "ThinnerAmmoLow");
    RegisterCommand(self, "PaintAmmoLow");
    RegisterCommand(self, "TrackerBar");
    RegisterCommand(self, "PlayMovie");
    RegisterCommand(self, "NextMovie");
    RegisterCommand(self, "PlayStartScreenMovie");
    RegisterCommand(self, "StartScreenEnd");
    RegisterCommand(self, "MainMenuMovieStop");
    RegisterCommand(self, "MainMenuEnd");
    RegisterCommand(self, "MainMenuDebugMenu");
    RegisterCommand(self, "MainMenuDebugSubmenu");
    RegisterCommand(self, "MainMenuLoad");
    RegisterCommand(self, "ExtrasMenuLoad");
    RegisterCommand(self, "MainMenuDelete");
    RegisterCommand(self, "MainMenuAction");
    RegisterCommand(self, "PauseMenuSave");
    RegisterCommand(self, "PauseMenuQuest");
    RegisterCommand(self, "PauseMenuQuestPos");
    RegisterCommand(self, "PauseMenuPin");
    RegisterCommand(self, "PauseMenu");
    RegisterCommand(self, "ShopMsg");
    RegisterCommand(self, "ShopMsgOver");
    RegisterCommand(self, "ShopMsgOut");
    RegisterCommand(self, "SetInput");
    RegisterCommand(self, "SFX");
    RegisterCommand(self, "Error");
    RegisterCommand(self, "Dialog");
    RegisterCommand(self, "SaveStartupCheck");
    RegisterCommand(self, "Extras");
    RegisterCommand(self, "ExtrasSub");
    RegisterCommand(self, "ExtrasRollover");
    RegisterCommand(self, "CheckpointFinished");
}
#endif

inline Name CopyContext(Name* source) {
    RetainName(source);
    return *source;
}
void* GetInput();
Name* GetContext(void*);
void SetContext(void*, const Name&);
void RegisterEvent(EntityDirectory*, ScriptEvent*, EventHandler*);
void SwitchState(MenuState*, int);
void PlayPendingMovie(MenuState*);
MenuSettings* Archive_GetHeaderRegion2B4(void*);
int Archive_IsLoading(void*);
struct SettingsHeader;
SettingsHeader* Archive_GetHeader(void*);
void LoadSettings(MenuState*, SettingsHeader*);
extern const int expectedArgs;

#ifdef RANGE_MenuUIUpdateInput
void UpdateInput(MenuState* self) {
    self->machine.Update(&self->previous);
    int state = self->machine.Current();
    if (!self->keepInputContext) {
        if (state >= 0xA00F && state <= 0xA012) state &= ~0xA000;
        Name copy = CopyContext(GetContext(GetInput()));
        if (copy.text != self->inputContexts[(unsigned short)state].text)
            SetContext(GetInput(), self->inputContexts[(unsigned short)state]);
        ReleaseName(&copy);
    }
}
#endif

#ifdef RANGE_MenuUISyncSettings
void SyncSettings(MenuState* self, void* archive) {
    MenuSettings* out = Archive_GetHeaderRegion2B4(archive);
    if (Archive_IsLoading(archive)) LoadSettings(self, Archive_GetHeader(archive));
    else {
        out->first = self->settings.first;
        out->second = self->settings.second;
        out->firstValue = self->settings.firstValue;
        out->secondValue = self->settings.secondValue;
    }
}
#endif

#ifdef RANGE_MenuUIStateEvent
void StateEvent(MenuState* self, ScriptEvent* event) {
    MenuNode* current = self->machine.Get(self->machine.Current());
    current->HandleEvent(event);
    switch (event->type) {
    case 0x45: {
        ScriptEvent filter;
        filter.dispatch = eventTable;
        filter.instigator = 0;
        filter.activator = 0;
        filter.type = 0x10;
        filter.instigator = world->player.id;
        RegisterEvent(directory, &filter, self);
        filter.type = 0x11;
        RegisterEvent(directory, &filter, self);
        filter.type = 0x72;
        RegisterEvent(directory, &filter, self);
        filter.type = 0x33;
        RegisterEvent(directory, &filter, self);
        break;
    }
    case 0x31: {
        void* options = static_cast<OptionsEvent*>(event)->options;
        MenuNode* state = self->machine.Get(4);
        if (state) {
            state->Configure(options);
            SwitchState(self, 4);
        }
        break;
    }
    case 0x0E:
        self->machine.Get(7)->HandleEvent(event);
        break;
    case 0x11:
    case 0x2E:
    case 0x2F:
    case 0x40:
    case 0x41:
    case 0x8011:
    case 0x8019:
    case 0x8035: {
        MenuNode* play = self->machine.Get(0xA00F);
        if (play != current) play->HandleEvent(event);
        break;
    }
    case 0xB0:
        PlayPendingMovie(self);
        break;
    }
}
#endif

#ifdef RANGE_MenuUIShowWatchParticle
int ShowWatchParticle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "GameState::ShowWatchParticle", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool show;
    PopBool(&args, show);
    PopHandle(&args, owner);
    if (show) CallMovie(ui, "WatchParticle", "Show", "");
    else CallMovie(ui, "WatchParticle", "Hide", "");
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

extern const char dialogTable[];
struct MenuConstants {
    char unknown00[0x1E8];
    int cursorKind;
    char unknown1EC[8];
    float width, height;
};
extern const MenuConstants metrics;
void SendDialogButton(void*, const int&);
void SetMovieData(void*, const char*, const void*, int);
void UpdateCursor(void*, const char*, const char*, int);
struct Cursor { int index, unknown04, x, y; };
void SelectCursor(void*, const Cursor&);

#ifdef RANGE_MenuUIInitDialog
Dialog* InitDialog(Dialog* self) {
    self->dispatch = (void*)dialogTable;
    self->choice = 0;
    self->frames = 0;
    self->depth = 0;
    return self;
}
#endif

#ifdef RANGE_MenuUIDialogInput
bool DialogInput(Dialog* self, const Name& mode, const Name& command, float x, float y) {
    const MenuConstants& scale = metrics;
    if (self->frames < 2 && !Matches(command.text, "MouseCursor")) return false;
    if (Matches(mode.text, "WaitForPlayerInput") && self->ready) {
        const char* action = command.text;
        if (Matches(action, "Accept")) {
            int button = 0;
            SendDialogButton(ui, button);
            self->frames = 0;
            return true;
        } else if (Matches(action, "Cancel")) {
            int button = 1;
            SendDialogButton(ui, button);
            self->frames = 0;
            return true;
        } else if (Matches(action, "Other")) {
            if (self->kind == 5) {
                int button = 3;
                SendDialogButton(ui, button);
                self->frames = 0;
                return true;
            }
        } else if (Matches(action, "PauseMenu")) {
            if (CanPause(gameState)) SwitchImmediate(gameState, 5);
            self->frames = 0;
            return true;
        } else if (Matches(action, "MouseCursor")) {
            Cursor cursor;
            cursor.index = 0;
            cursor.x = int(scale.width * x);
            cursor.y = int(scale.height * y);
            int data[] = {scale.cursorKind, cursor.x, cursor.y};
            SetMovieData(ui, "_global.P1_CURSOR_DATA", data, 3);
            UpdateCursor(ui, "Cursor", "Update", 1);
            SelectCursor(ui, cursor);
            return true;
        }
    }
    return false;
}
#endif

#ifdef RANGE_MenuUINextDialog
int NextDialog(Dialog* self, int, Transition* transition) {
    if (self->quit) {
        self->quit = false;
        return -2;
    }
    if (transition) return transition->next;
    return -1;
}
#endif

#ifdef RANGE_MenuUIInitError
ErrorMenu* InitError(ErrorMenu* self) {
    self->dispatch = errorTable;
    self->wasPaused = false;
    self->ready = false;
    self->buttons = 0;
    self->reloaded = false;
    self->result = 0;
    return self;
}
#endif

#ifdef RANGE_MenuUIEnterError
void EnterError(ErrorMenu* self, int, int previous, Transition* transition) {
    self->ready = false;
    self->reloaded = false;
    if (transition) transition->next = -1;
    self->wasPaused = IsPaused(gameClock);
    if (!self->wasPaused) SetPaused(gameClock, true);
    Suspend();
    PauseAudio();
    self->previous = previous;
    FreezeEffects(effects);
}
#endif

#ifdef RANGE_MenuUILeaveError
void LeaveError(ErrorMenu* self) {
    if (!self->wasPaused) SetPaused(gameClock, false);
    CallMovie(ui, "Close", "Menu", "Error");
    Resume();
    Unpause();
    RestoreEffects(effects);
}
#endif

#ifdef RANGE_MenuUIConfigureError
void ConfigureError(ErrorMenu* self, const ErrorOptions* options) {
    self->result = 0;
    if (options->controller) {
        CallMovie(ui, "ErrorCommand", "CNTRL_MESSAGE", options->message);
        self->buttons = 0;
    } else {
        CallMovie(ui, "ErrorCommand", "MESSAGE", options->message);
        CallMovie(ui, "ErrorCommand", "ABUTTON", options->accept);
        if (options->cancel) {
            CallMovie(ui, "ErrorCommand", "BBUTTON", options->cancel);
            self->buttons = 2;
        } else self->buttons = 1;
    }
}
#endif

#ifdef RANGE_MenuUIErrorMessage
void ErrorMessage(ErrorMenu* self, const char* menu, const char* command) {
    if (strcmp("Error", menu) == 0) {
        if (strcmp("FadeInComplete", command) == 0) {
            self->ready = true;
        } else if (strcmp("FadeOutComplete", command) == 0) {
            int result = self->result;
            ResultEvent event;
            event.type = 0x98;
            event.instigator = 0;
            event.activator = 0;
            event.dispatch = resultTable;
            event.result = result;
            Broadcast(directory, &event, 0);
        }
    } else {
        gameState->Forward(self->previous, menu, command);
    }
}
#endif

#ifdef RANGE_MenuUIErrorEvent
void ErrorEvent(ErrorMenu* self, ScriptEvent* event) {
    if (event->type == 0x99) FadeIn(self);
    else if (event->type == 0x9A && self->result == 0) FadeOut(self);
    else if (event->type == 0x9B) self->reloaded = true;
    else if (event->type == 0x9C) {
        MenuNode* previous = GetState(gameState, self->previous);
        if (previous) previous->HandleEvent(event);
    }
}
#endif

#ifdef RANGE_MenuUIErrorInput
bool ErrorInput(ErrorMenu* self, const Name& mode, const Name& command) {
    if (self->ready && Matches(mode.text, "WaitForPlayerInput")) {
        int buttons = self->buttons;
        if (buttons >= 1 && Matches(command.text, "AcceptRelease")) {
            self->result = 1;
            FadeOut(self);
            return true;
        }
        if (buttons >= 2 && Matches(command.text, "CancelRelease")) {
            self->result = 2;
            FadeOut(self);
            return true;
        }
    }
    return false;
}
#endif

#ifdef RANGE_MenuUIFadeIn
void FadeIn(ErrorMenu* self) {
    self->ready = false;
    CallMovie(ui, "Open", "Menu", "Error");
    CallMovie(ui, "ErrorCommand", "FADEIN", "");
}
#endif

#ifdef RANGE_MenuUIEnterFlyCamera
void EnterFlyCamera(void*, int, int, Transition* transition) {
    if (transition) transition->next = -1;
}
#endif

#ifdef RANGE_MenuUIFlyCameraInput
bool FlyCameraInput(void*, const Name& mode, const Name& command) {
    if (Matches(mode.text, "FlyCamera") && Matches(command.text, "PauseMenu") && CanPause(gameState))
        SwitchImmediate(gameState, 5);
    return false;
}
#endif

#ifdef RANGE_MenuUIEnterCutscene
void EnterCutscene(Cutscene* self, int, int, Transition* transition) {
    if (transition) transition->next = -1;
    CallMovie(ui, "Close", "Menu", "Black");
    ++self->depth;
    SetHUD(gameState, false, true);
    SetReticles(gameState, false);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.type = 0x8B;
    event.instigator = 0;
    event.activator = 0;
    Broadcast(directory, &event, 0);
}
#endif

#ifdef RANGE_MenuUILeaveCutscene
void LeaveCutscene(Cutscene* self, int, int state) {
    ScriptEvent event;
    event.dispatch = eventTable;
    event.type = 0x8C;
    event.instigator = 0;
    event.activator = 0;
    Broadcast(directory, &event, 0);
    if (--self->depth == 0 && !IsLocked(gameState) && state == 0xA00F) {
        Forwarder* state = gameState;
        SetHUD(state, HUDVisible(state), true);
        state = gameState;
        SetReticles(state, ReticlesVisible(state));
    }
}
#endif

#ifdef RANGE_MenuUICutsceneMessage
int CutsceneMessage(Cutscene*, const char* menu) {
    return strcmp("MainMenuPick", menu);
}
#endif

#ifdef RANGE_MenuUICutsceneInput
bool CutsceneInput(Cutscene*, const Name& mode, const Name& command) {
    if (Matches(mode.text, "CutScene")) {
        const char* action = command.text;
        if (Matches(action, "MovieSkip")) return true;
        if (Matches(action, "PauseMenu") && CanPause(gameState))
            SwitchImmediate(gameState, 5);
    }
    return false;
}
#endif
}
struct MainMenu {
    char unknown00[8];
    Name selected;
    float timeout;
    bool start, unknown11, next, unknown13;
    bool developer, unknown15, custom;
    int unknown18, unknown1C;
    char unknown20[12];
    float startTime;
    Name startLevel;
    char unknown34[0x30];
    Name defaultSlot;
};
struct MenuSetting {
    char unknown00[12];
    const char* text;
    char unknown10[12];
    float value;
};
extern "C" {
extern void* settings;
extern const float lower, upper;
MenuSetting* GetSetting(void*, const char*, const char*, float, float);
#ifdef RANGE_MenuUIReadTimeout
void ReadTimeout(MainMenu* self) {
    self->timeout = GetSetting(settings, "MainMenuTimeout", "15.0", lower, upper)->value;
}
#endif

}
