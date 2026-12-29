#include "ReferenceCount.h"
#include "Scripting/ScriptContext.h"

struct SlotImageBase {
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
};
struct SlotImage : SlotImageBase {
    unsigned refs;
};
struct SlotPreview {
    SlotImage* image;
    bool dirty;
    void Assign(SlotImage* const& next) {
        SlotImage* old = image;
        if (old != next) {
            if (old && !DecrementReference(old->refs)) old->Destroy();
            image = next;
            if (image) IncrementReference(image->refs);
        }
    }
};

struct FrontMenu {
    char unknown00[8];
    Name nextMovie;
    float timeout;
    bool start, unknown11, extras, playing, developer, ready;
    bool custom, unknown17;
    unsigned frames;
    int unknown1C;
    int x, y;
    int slot;
    float startTime;
    Name level;
    SlotPreview previews[4];
    const char* paths[4];
    Name defaultSlot;
    const char* loaded;
    const char* missing;
};
struct MenuOptions {
    const void* dispatch;
    int selection;
    Name label;
    bool close;
    int x, y;
    unsigned frames;
};
struct TitleScreen {
    const void* dispatch;
    float timeout;
    Name intro, loop;
    bool playing, finished, accepted, allowStart, flag, queued;
    int delay, initialDelay;
};
struct FrontSettings {
    bool leftHanded, unknown01;
    int effectsVolume, musicVolume;
};
struct FrontClock {
    char unknown00[0x20];
    double time;
    char unknown28[0x20];
    float delta;
};
struct FrontSetting {
    char unknown00[12];
    const char* text;
    char unknown10[12];
    float value;
};
struct FrontMetrics {
    float zero;
    char unknown04[0x14];
    float maxDelta;
    char unknown1C[0x24];
    float inactiveTimeout;
    char unknown44[0x1B0];
    float width, height;
    int mainCursor;
};
struct CursorEvent { int action, button, x, y; };
struct MenuTransition { int unknown00[2]; int next; };
struct FrontSlot {
    bool unused;
    int status;
    char unknown08[0x134];
    int playTime;
    char unknown140[0x18C];
    bool reset;
    char unknown2CD[0x5B];
};

extern "C" {
extern void *ui, *gameState, *saves, *movies, *settings;
extern FrontClock* gameClock;
extern const FrontMetrics metrics;
extern const float low, high, lower, upper, inactive;
extern const char optionsTable[], titleTable[], sounds[];
int strcmp(const char*, const char*);
int Format(char*, unsigned, const char*, ...);
void CallMovie(void*, const char*, const char*, const char*);
void SetMovieData(void*, const char*, const void*, int);
void SelectCursor(void*, const CursorEvent&);
void UpdateCursor(void*, const char*, const char*, int);
void SendButton(void*, const int&);
void ReadTimeout(FrontMenu*);
void RefreshSlots(FrontMenu*);
FrontSlot* ReadSlots(void*);
FrontSlot* CurrentSlot(void*);
void SetPlayTime(void*, int);
FrontSettings* GetOptions(void*);
void SetPaused(FrontClock*, bool);
void SetHUD(void*, bool, bool);
void SetReticles(void*, bool);
void ResetState(void*, int);
bool GetFlag(void*);
FrontSetting* GetSetting(void*, const char*, const char*, float, float);
FrontSetting* Lookup(void*, const char*);
void QueueMovie(void*, const char*);
bool IsPlaying(void*);
int PlayMovie(void*, const char*, int);
void SetPlaying(void*, bool);
void QueueLoop(TitleScreen*);
void ExitTitle(TitleScreen*, bool);
void PlaySound(const char*, EntityView*, int, int);
void PlayEvent(const char*, EntityView*, int, int);

inline bool Matches(const char* a, const char* b) {
    if (a == b) return true;
    if (!b || !a) return false;
    return strcmp(a, b) == 0;
}

inline void ReplaceText(Name& name, const char* text) {
    if (name.text != text) {
        Name old = name;
        name.text = Intern(text);
        ReleaseName(&old);
    }
}

#ifdef RANGE_FrontUIResetCursor
void ResetCursor(FrontMenu* self) {
    self->x = 0;
    self->y = 0;
    CursorEvent cursor;
    cursor.action = 2;
    cursor.button = 0;
    cursor.x = 0;
    cursor.y = 0;
    SelectCursor(ui, cursor);
}
#endif

#ifdef RANGE_FrontUIMainEvent
void MainEvent(FrontMenu* self, const ScriptEvent* event) {
    unsigned type = event->type;
    if (type == 0x9C) {
        RefreshSlots(self);
        CallMovie(ui, "LoadGameCommand", "REFRESH", "");
        self->ready = true;
    } else if (type == 0x9D) {
        self->start = true;
        SetPlayTime(gameState, CurrentSlot(saves)->playTime);
    }
}
#endif

#ifdef RANGE_FrontUIEmptySlot
bool EmptySlot(FrontMenu*, int index) {
    FrontSlot* slots = ReadSlots(saves);
    return slots[index].unused && slots[index].status == 0;
}
#endif

#ifdef RANGE_FrontUINavigate
int Navigate(int previous, float x, float y) {
    if (x < low) return previous == 1 ? 0 : 1;
    if (y < low) {
        int next = 3;
        if (previous == 3) next = 0;
        return next;
    }
    if (x > high) {
        int next = 2;
        if (previous == 2) next = 0;
        return next;
    }
    if (y > high) {
        int next = 4;
        if (previous == 4) next = 0;
        return next;
    }
    return 0;
}
#endif

#ifdef RANGE_FrontUIInitOptions
MenuOptions* InitOptions(MenuOptions* self) {
    self->dispatch = optionsTable;
    self->selection = 0;
    self->label.text = Intern("");
    self->close = false;
    self->frames = 0;
    return self;
}
#endif

#ifdef RANGE_FrontUIEnterOptions
void EnterOptions(MenuOptions* self, int, int, MenuTransition* transition) {
    self->frames = 0;
    FrontSettings* options = GetOptions(gameState);
    int data[] = {options->leftHanded, options->effectsVolume, options->musicVolume};
    SetMovieData(ui, "_global.OPTION_SETTINGS", data, 3);
    CallMovie(ui, "Open", "Menu", "Options");
    if (transition) transition->next = -1;
    self->close = false;
    CursorEvent cursor;
    cursor.action = 2;
    cursor.button = 0;
    cursor.x = 0;
    cursor.y = 0;
    SelectCursor(ui, cursor);
}
#endif

#ifdef RANGE_FrontUILeaveOptions
void LeaveOptions(MenuOptions*) {
    CallMovie(ui, "Close", "Menu", "Options");
}
#endif

#ifdef RANGE_FrontUIUpdateOptions
void UpdateOptions(MenuOptions* self) {
    if (self->frames < 2) ++self->frames;
}
#endif

#ifdef RANGE_FrontUIMainInput
bool MainInput(FrontMenu* self, const Name& mode, const Name& command, float x, float y) {
    const FrontMetrics& scale = metrics;
    if (Matches(mode.text, "Menu") && self->ready) {
        if (self->frames < 2 && !Matches(command.text, "MouseCursor")) return false;
        const char* action = command.text;
        if (Matches(action, "Accept")) {
            CursorEvent cursor;
            cursor.action = 1;
            cursor.button = 0;
            cursor.x = self->x;
            cursor.y = self->y;
            SelectCursor(ui, cursor);
            self->frames = 0;
            return true;
        } else if (Matches(action, "Accept_Released")) {
            CursorEvent cursor;
            cursor.action = 2;
            cursor.button = 0;
            cursor.x = self->x;
            cursor.y = self->y;
            SelectCursor(ui, cursor);
            int button = 0;
            SendButton(ui, button);
            ReadTimeout(self);
            self->frames = 0;
            return true;
        } else if (Matches(action, "Minus")) {
            int button = 5;
            SendButton(ui, button);
            ReadTimeout(self);
            self->frames = 0;
            return true;
        } else if (Matches(action, "Back")) {
            int button = 1;
            SendButton(ui, button);
            ReadTimeout(self);
            self->frames = 0;
            return true;
        } else if (Matches(action, "DpadUp")) {
            int button = 8;
            SendButton(ui, button);
            ReadTimeout(self);
            self->frames = 0;
            return true;
        } else if (Matches(action, "DpadDown")) {
            int button = 9;
            SendButton(ui, button);
            ReadTimeout(self);
            self->frames = 0;
            return true;
        } else if (Matches(action, "DpadLeft")) {
            int button = 10;
            SendButton(ui, button);
            ReadTimeout(self);
            self->frames = 0;
            return true;
        } else if (Matches(action, "DpadRight")) {
            int button = 11;
            SendButton(ui, button);
            ReadTimeout(self);
            self->frames = 0;
            return true;
        } else if (Matches(action, "MouseCursor")) {
            CursorEvent cursor;
            cursor.action = 0;
            cursor.x = int(scale.width * x);
            cursor.y = int(scale.height * y);
            if (self->x != cursor.x || self->y != cursor.y) ReadTimeout(self);
            self->x = cursor.x;
            self->y = cursor.y;
            int data[] = {scale.mainCursor, cursor.x, cursor.y};
            SetMovieData(ui, "_global.P1_CURSOR_DATA", data, 3);
            UpdateCursor(ui, "Cursor", "FastUpdate", 1);
            SelectCursor(ui, cursor);
        }
    }
    return false;
}
#endif

#ifdef RANGE_FrontUIInitTitle
TitleScreen* InitTitle(TitleScreen* self) {
    self->dispatch = titleTable;
    self->timeout = inactive;
    self->intro.text = emptyName;
    self->loop.text = emptyName;
    self->playing = false;
    self->finished = false;
    self->accepted = false;
    self->allowStart = false;
    self->flag = false;
    self->queued = false;
    self->delay = self->initialDelay;
    self->initialDelay = 4;
    return self;
}
#endif

#ifdef RANGE_FrontUIEnterTitle
void EnterTitle(TitleScreen* self, int, int, MenuTransition* transition) {
    SetPaused(gameClock, true);
    CallMovie(ui, "Open", "Menu", "Start");
    SetHUD(gameState, false, true);
    SetReticles(gameState, false);
    self->finished = false;
    self->accepted = false;
    self->playing = false;
    self->queued = false;
    self->delay = self->initialDelay;
    const char* loop = self->loop.text;
    if (loop != "") {
        Name old = {loop};
        self->loop.text = Intern("");
        ReleaseName(&old);
    }
    ResetState(gameState, 0);
    self->flag = GetFlag(gameState);
    FrontSetting* timeout = GetSetting(settings, "StartScreenTimeout", "60.0", lower, upper);
    self->timeout = timeout->value + float(gameClock->time);
    self->allowStart = false;
    if (transition) transition->next = -1;
}
#endif

#ifdef RANGE_FrontUIQueueLoop
void QueueLoop(TitleScreen* self) {
    if (!self->queued && self->loop.text != emptyName && !Matches(self->loop.text, "")) {
        if (self->delay == 0) {
            QueueMovie(movies, self->loop.text);
            self->queued = true;
        }
        --self->delay;
    }
}
#endif

#ifdef RANGE_FrontUIUpdateTitle
void UpdateTitle(TitleScreen* self) {
    const FrontMetrics& limits = metrics;
    if (!self->queued) QueueLoop(self);
    bool wasPlaying = self->playing;
    self->playing = IsPlaying(movies);
    if (wasPlaying && !self->playing && self->loop.text != emptyName) {
        if (PlayMovie(movies, self->loop.text, 0x22D)) self->playing = IsPlaying(movies);
        self->allowStart = true;
        const char* loop = self->loop.text;
        if (loop != "") {
            Name old = {loop};
            self->loop.text = Intern("");
            ReleaseName(&old);
        }
    }
    SetPlaying(gameState, self->playing);
    if (self->timeout > limits.zero) {
        float delta = gameClock->delta;
        self->timeout -= delta < limits.maxDelta ? delta : limits.maxDelta;
        if (self->timeout <= limits.zero) {
            ExitTitle(self, true);
            self->timeout = limits.inactiveTimeout;
        }
    }
}
#endif

#ifdef RANGE_FrontUINextTitle
int NextTitle(TitleScreen* self) {
    if (self->finished) {
        self->finished = false;
        return self->accepted ? 0xA011 : 0xA00F;
    }
    return -1;
}
#endif

#ifdef RANGE_FrontUIExitTitle
void ExitTitle(TitleScreen* self, bool fade) {
    if (fade) CallMovie(ui, "StartScreenCommand", "FADEOUT", "");
    else self->finished = true;
}
#endif

#ifdef RANGE_FrontUITitleMessage
void TitleMessage(TitleScreen* self, const char* command) {
    if (strcmp("StartScreenEnd", command) == 0) {
        self->finished = true;
    } else if (strcmp("PlayStartScreenMovie", command) == 0) {
        FrontSetting* intro = Lookup(settings, "UI_StartScreen_IntroMovie");
        FrontSetting* loop = Lookup(settings, "UI_StartScreen_LoopMovie");
        char path[256];
        Format(path, sizeof(path), "Movies/%s", intro->text);
        if (PlayMovie(movies, path, 0x208)) {
            self->playing = true;
            CallMovie(ui, "Close", "Menu", "Black");
        }
        Format(path, sizeof(path), "Movies/%s", loop->text);
        ReplaceText(self->loop, path);
        Handle player = world->player;
        PlaySound("Play_music_screen_title", ResolveEntity(player), 0, 0);
        CallMovie(ui, "StartScreenCommand", "FADEIN", "");
    }
}
#endif

#ifdef RANGE_FrontUITitleInput
bool TitleInput(TitleScreen* self, const Name& mode, const Name& command) {
    if (Matches(mode.text, "Menu") && Matches(command.text, "Accept") && self->allowStart) {
        Handle player = world->player;
        PlayEvent(sounds + 0x18C, ResolveEntity(player), 0, 0);
        ExitTitle(self, false);
        self->accepted = true;
        self->allowStart = false;
        return true;
    }
    return false;
}
#endif

struct MenuString { char* text; };
struct SlotEvent : ScriptEvent { int slot; };
struct DeleteEvent : SlotEvent { bool confirm; };
struct SaveManager { char unknown00[0xA80]; bool ready; };
extern const char slotTable[], deleteTable[];
void MakeString(MenuString*, const char*);
void ReleaseString(MenuString*, int);
unsigned FindLast(MenuString*, char);
unsigned StringLength(MenuString*);
void Substring(MenuString*, MenuString*, unsigned, unsigned);
const char* CStr(MenuString*);
void AssignString(MenuString*, const char*);
int ParseInt(const char*);
void StartGame(FrontMenu*);
int ParseSlot(FrontMenu*, const char*);
bool EmptySlot(FrontMenu*, int);
void SelectSlot(void*, int);
void ClearSlot(void*);
void StopMovie(void*);
void CheckStartup(void*, int);
void Broadcast(EntityDirectory*, ScriptEvent*, int);

inline int SlotIndex(MenuString& label) {
    unsigned pos = FindLast(&label, 't');
    MenuString number;
    Substring(&number, &label, pos + 1, StringLength(&label));
    AssignString(&label, CStr(&number));
    ReleaseString(&number, -1);
    return ParseInt(CStr(&label)) - 1;
}

#ifdef RANGE_FrontUIParseSlot
int ParseSlot(FrontMenu*, const char* value) {
    MenuString label;
    MakeString(&label, value);
    int index = SlotIndex(label);
    ReleaseString(&label, -1);
    return index;
}
#endif

#ifdef RANGE_FrontUIMainMessage
void MainMessage(FrontMenu* self, const char* menu, const char* command) {
    MenuString label;
    if (strcmp("MainMenuPick", menu) == 0) {
        if (strcmp("StartGameButton", command) == 0 && static_cast<SaveManager*>(saves)->ready) {
            StartGame(self);
            SetPlayTime(gameState, 0);
        }
    } else if (strcmp("MainMenuAction", menu) == 0) {
        if (strcmp("FadeInComplete", command) == 0) {
            CursorEvent cursor;
            cursor.action = 2;
            cursor.button = 0;
            cursor.x = 0;
            cursor.y = 0;
            SelectCursor(ui, cursor);
            self->ready = true;
        } else if (strcmp("MenuOver", command) == 0) {
            Handle player = world->player;
            EntityView* entity = ResolveEntity(player);
            if (entity) PlayEvent(sounds + 0x13A, entity, 0, 0);
        }
    } else if (strcmp("MainMenuLoad", menu) == 0) {
        self->ready = false;
        self->slot = ParseSlot(self, command);
        FrontSlot* slots = ReadSlots(saves);
        if (slots[self->slot].unused || slots[self->slot].reset) {
            SelectSlot(saves, self->slot);
            if (slots[self->slot].unused) ClearSlot(saves);
            StartGame(self);
            SetPlayTime(gameState, 0);
        } else {
            SlotEvent event;
            event.type = 0x9F;
            event.instigator = 0;
            event.activator = 0;
            event.dispatch = slotTable;
            event.slot = self->slot;
            Broadcast(directory, &event, 0);
            ReplaceText(self->level, "");
        }
    } else if (strcmp("ExtrasMenuLoad", menu) == 0) {
        self->slot = ParseSlot(self, command);
        SelectSlot(saves, self->slot);
        self->extras = true;
    } else if (strcmp("MainMenuDelete", menu) == 0) {
        MakeString(&label, command);
        unsigned pos = FindLast(&label, 't');
        MenuString number;
        Substring(&number, &label, pos + 1, StringLength(&label));
        AssignString(&label, CStr(&number));
        ReleaseString(&number, -1);
        self->slot = ParseInt(CStr(&label)) - 1;
        if (EmptySlot(self, self->slot)) {
            Handle player = world->player;
            EntityView* entity = ResolveEntity(player);
            if (entity) PlayEvent(sounds + 0x16E, entity, 0, 0);
        } else {
            int index = self->slot;
            DeleteEvent event;
            event.type = 0xA0;
            event.instigator = 0;
            event.activator = 0;
            event.dispatch = deleteTable;
            event.slot = index;
            event.confirm = true;
            Broadcast(directory, &event, 0);
            self->ready = false;
        }
        ReleaseString(&label, -1);
    } else if (strcmp("MainMenuEnd", menu) == 0) {
        self->start = true;
    } else if (strcmp("PlayMovie", menu) == 0) {
        CursorEvent cursor;
        cursor.action = 0;
        cursor.x = 0;
        cursor.y = 0;
        SelectCursor(ui, cursor);
        char path[256];
        Format(path, sizeof(path), "Movies/%s", command);
        if (PlayMovie(movies, path, 0x204)) {
            self->playing = true;
            self->ready = false;
        }
        self->playing = IsPlaying(movies);
        SetPlaying(gameState, self->playing);
    } else if (strcmp("NextMovie", menu) == 0) {
        ReplaceText(self->nextMovie, command);
        char path[256];
        Format(path, sizeof(path), "Movies/%s", command);
        QueueMovie(movies, path);
    } else if (strcmp("MainMenuMovieStop", menu) == 0) {
        StopMovie(movies);
        self->playing = false;
    } else if (strcmp("SaveStartupCheck", menu) == 0) {
        CheckStartup(saves, 0);
    } else if (strcmp("SFX", menu) == 0) {
        Handle player = world->player;
        EntityView* entity = ResolveEntity(player);
        if (entity) PlaySound(command, entity, 0, 0);
    }
}
#endif

struct FrontAction {
    int fields[4];
    bool flag;
};
extern void* actions;
extern const int movieArgs;
extern const float waitTime, actionDelay;
void StoreMovie(void*, const Name&, bool, bool);
void Notify(EntityDirectory*, ScriptEvent*, int);
int FixedString_Length(Name*);
int CanYield(Registry*, ScriptArgs*);
int Yield(ScriptArgs*, float);
void BeginScript(Registry*, const char*);
void PushPlayer(Registry*, const Handle&);
void RunAction(void*, int, FrontAction*, const Name&, int, float);
void StopMusic();
void* GetInput();
void EnableAction(void*, int, bool);
void UpdateFeedback(void*, bool);
void SetFlag(void*, bool);
void SetMenuFlag1(void*, bool);
void SetMenuFlag2(void*, bool);
void ResetCursor(FrontMenu*);

#ifdef RANGE_FrontUIIPlayMovie
int IPlayMovie(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 2, "GameState::IPlayMovie", movieArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    Handle owner;
    Name movie = {emptyName};
    bool first = true;
    bool second = true;
    int count = Count(&args);
    if (count > 3) {
        second = true;
        PopBool(&args, second);
    }
    if (count > 2) {
        first = true;
        PopBool(&args, first);
    }
    if (count > 1) PopName(&args, movie);
    if (count > 0) PopHandle(&args, owner);
    if (FixedString_Length(&movie)) {
        StoreMovie(gameState, movie, first, second);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.instigator = 0;
        event.activator = 0;
        event.type = 0xB0;
        Notify(directory, &event, 0);
        if (CanYield(GetRegistry(), &args)) {
            int result = Yield(&args, waitTime);
            ReleaseName(&movie);
            ReleaseArgs(&args, -1);
            return result;
        }
    }
    ReleaseName(&movie);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_FrontUILeaveTitle
inline void ClearTitleMovie(TitleScreen* self) {
    const char* loop = self->loop.text;
    if (loop != "") {
        Name old = {loop};
        self->loop.text = Intern("");
        ReleaseName(&old);
    }
}

void LeaveTitle(TitleScreen* self) {
    SetPaused(gameClock, false);
    CallMovie(ui, "Close", "Menu", "Start");
    self->allowStart = false;
    self->playing = false;
    self->queued = false;
    self->delay = self->initialDelay;
    ClearTitleMovie(self);
    if (!self->accepted) {
        StopMovie(movies);
        self->playing = false;
        SetPlaying(gameState, false);
        CallMovie(ui, "Open", "Menu", "Black");
        StopMusic();
        BeginScript(GetRegistry(), "PreStartScreenAction");
        Handle player = world->player;
        PushPlayer(GetRegistry(), player);
        FrontAction action;
        action.fields[0] = 0;
        action.fields[1] = 0;
        action.fields[2] = 0;
        action.fields[3] = 0;
        action.flag = false;
        Name name = {emptyName};
        RunAction(actions, 1, &action, name, 0, actionDelay);
        ReleaseName(&name);
    } else {
        CallMovie(ui, "Close", "Menu", "Black");
        if (self->flag) {
            self->flag = false;
            void* input = GetInput();
            EnableAction(input, 0, true);
            UpdateFeedback(input, true);
            SetFlag(gameState, false);
        }
    }
    self->accepted = false;
}
#endif

#ifdef RANGE_FrontUIEnterMainMenu
void EnterMainMenu(FrontMenu* self, int, int previous, MenuTransition* transition) {
    self->frames = 0;
    self->extras = false;
    self->playing = false;
    SetPaused(gameClock, true);
    RefreshSlots(self);
    CallMovie(ui, "Open", "Menu", "Main");
    SetHUD(gameState, false, previous != 0xA010);
    if (self->nextMovie.text != "") {
        Name old = self->nextMovie;
        self->nextMovie.text = Intern("");
        ReleaseName(&old);
    }
    self->start = false;
    self->unknown11 = false;
    const char* level = self->level.text;
    if (level != "") {
        Name old = {level};
        self->level.text = Intern("");
        ReleaseName(&old);
    }
    self->unknown1C = 0;
    self->ready = false;
    ResetCursor(self);
    ReadTimeout(self);
    self->startTime = metrics.zero;
    if (self->developer) CallMovie(ui, "MainMenuTrigger", "ShowDevLevelLoad", "true");
    else CallMovie(ui, "MainMenuTrigger", "ShowDevLevelLoad", "false");
    if (self->custom) CallMovie(ui, "MainMenuTrigger", "UseCustomLevelLoad", "");
    if (transition) transition->next = -1;
    SetMenuFlag1(gameState, true);
    SetMenuFlag2(gameState, true);
    CursorEvent cursor;
    cursor.action = 2;
    cursor.button = 0;
    cursor.x = 0;
    cursor.y = 0;
    SelectCursor(ui, cursor);
}
#endif

#ifdef RANGE_FrontUINextMainMenu
int NextMainMenu(FrontMenu* self) {
    if (self->start) {
        float now = float(gameClock->time);
        if (self->startTime < now) return 0xA00F;
    }
    if (self->extras) {
        self->extras = false;
        return 12;
    }
    return -1;
}
#endif

struct SlotFile { char storage[0x15C]; };
struct LoadedImage { SlotImage* image; };
extern void* textures;
void InitSlotFile(SlotFile*);
const char* AssetPath(const char*, int, int);
int FindAsset(SlotFile*, const char*);
void CloseAsset(SlotFile*);
void ClearSlotFile(SlotFile*, int);
void LoadPreview(LoadedImage*, void*, const char*);
void SetPreviewPath(void*, const char*, const char*);
void SetSlotName(FrontMenu*, int, const Name&);

#ifdef RANGE_FrontUISetSlotName
void SetSlotName(FrontMenu* self, int index, const Name& name) {
    SlotFile file;
    InitSlotFile(&file);
    if (FindAsset(&file, AssetPath(name.text, 1, 1))) {
        CloseAsset(&file);
        LoadedImage preview;
        LoadPreview(&preview, textures, name.text);
        self->previews[index].Assign(preview.image);
        if (preview.image) {
            bool enabled = OSDisableInterrupts() != 0;
            unsigned refs = --preview.image->refs;
            OSRestoreInterrupts(enabled);
            if (!refs) preview.image->Destroy();
        }
        self->previews[index].dirty = false;
        SetPreviewPath(ui, self->paths[index], self->loaded);
    } else {
        SetPreviewPath(ui, self->paths[index], self->missing);
    }
    ClearSlotFile(&file, -1);
}
#endif

#ifdef RANGE_MenuUIReadTimeout
void ReadTimeout(FrontMenu* self) {
    self->timeout = GetSetting(settings, "MainMenuTimeout", "15.0", lower, upper)->value;
}
#endif
}
