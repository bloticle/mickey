#include "Components/Dispatch.h"
#include "Scripting/ScriptContext.h"

struct MenuDisplay : Unresolved<8, 0x8C> {
    virtual bool Widescreen() const = 0;
};
struct LoadRequest { char unknown00[12]; };
struct ArchiveManager : Unresolved<8, 0x2C> {
    virtual unsigned char Load(LoadRequest*) = 0;
};
struct Setting {
    char unknown00[12];
    const char* text;
    char unknown10[8];
    int value;
};
struct Effect;
struct MenuEffects;
struct UI;

extern "C" {
extern MenuDisplay* platform;
extern UI* ui;
extern MenuEffects* effects;
extern ArchiveManager* archives;
extern void *handlers, *properties, *timer, *extraHandler;
extern void *settings, *effectManager;
extern const float lower, upper;
void RegisterMenu(UI*, const Name&, void*);
void RegisterHandlers(void*);
void RegisterTimer(void*);
void RegisterExtra(void*);
void RegisterProperties(void*);
void RegisterEffects(MenuEffects*);
void Broadcast(EntityDirectory*, ScriptEvent*, int);
void OpenMovie(UI*, const char*, bool);
void CloseMovie(UI*);
void OpenArchive(ArchiveManager*, const char*, int, int*);
bool Loaded(ArchiveManager*, const char*);
void CloseArchive(ArchiveManager*, const char*, int);
void LoadMainEffects(MenuEffects*, ArchiveManager*);
void UnloadMainEffects(MenuEffects*, ArchiveManager*);
void LoadEffects(MenuEffects*, const char*, const char*, const char*, ArchiveManager*);
void UnloadEffects(MenuEffects*, const char*, const char*, ArchiveManager*);
void ReloadMovie(UI*, const char*);
void EffectsPath(char*, unsigned);
int Format(char*, unsigned, const char*, ...);
Setting* GetSetting(void*, const char*, const char*, float, float);
void InitLoad(LoadRequest*);
const char* GetAssetName(const char*, int, int);
void SetAssetName(LoadRequest*, const Name&);
void ReadEffect(LoadRequest*, Effect**);
bool AddEffect(void*, const Name&, Effect*);
void FinishEffect(Effect*);
void ClearLoad(LoadRequest*, int);
void RemoveEffect(void*, const Name&);

#ifdef RANGE_SceneUIReloadMovie
void ReloadMovie(UI* self, const char* path) {
    OpenMovie(self, path, false);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.instigator = 0;
    event.activator = 0;
    event.type = 0xAF;
    Broadcast(directory, &event, 0);
    RegisterHandlers(handlers);
    RegisterEffects(effects);
    RegisterProperties(properties);
    RegisterTimer(timer);
    RegisterExtra(extraHandler);
}
#endif

#ifdef RANGE_SceneUIEffectsPath
void EffectsPath(char* dst, unsigned length) {
    if (platform->Widescreen()) Format(dst, length, "%s", "MainMenuEffects.pak");
    else Format(dst, length, "%s", "MainMenuEffects_Standard.pak");
}
#endif

#ifdef RANGE_SceneUIOpenMainMenu
void OpenMainMenu(UI* self) {
    ArchiveManager* manager = archives;
    int result = 0;
    OpenArchive(manager, "MainMenuTextures.pak", 1, &result);
    char path[32];
    EffectsPath(path, sizeof(path));
    result = 0;
    OpenArchive(manager, path, 1, &result);
    LoadMainEffects(effects, manager);
    ReloadMovie(self, "HUDElements/Flash/Cooked/FE_Container.gfx");
}
#endif

#ifdef RANGE_SceneUIReturnToHUD
void ReturnToHUD(UI* self) {
    CloseMovie(self);
    ArchiveManager* manager = archives;
    char path[32];
    EffectsPath(path, sizeof(path));
    if (Loaded(manager, path)) {
        UnloadMainEffects(effects, manager);
        CloseArchive(manager, path, 1);
    }
    CloseArchive(manager, "MainMenuTextures.pak", 1);
    ReloadMovie(self, "HUDElements/Flash/Cooked/MickeyContainer.gfx");
}
#endif

inline void RegisterCommand(void* handler, const char* command) {
    Name key = {Intern(command)};
    RegisterMenu(ui, key, handler);
    ReleaseName(&key);
}

#ifdef RANGE_SceneUIRegisterProperties
void RegisterProperties(void* self) {
    RegisterCommand(self, "RegisterEntityComponentProperty");
    RegisterCommand(self, "HUD_RESET");
}
#endif

#ifdef RANGE_SceneUIRegisterEffects
void RegisterEffects(MenuEffects* self) {
    RegisterCommand(self, "UPDATE_EFFECT");
    RegisterCommand(self, "SPAWN_EFFECT");
    RegisterCommand(self, "DESPAWN_EFFECT");
    RegisterCommand(self, "STOP_EMITTERS");
    RegisterCommand(self, "START_EMITTERS");
}
#endif

#ifdef RANGE_SceneUILoadPinEffects
void LoadPinEffects(MenuEffects* self, ArchiveManager* manager) {
    if (platform->Widescreen())
        LoadEffects(self, "PauseMenuPinEffectCount", "PauseMenuPinEffect%03d", "PauseMenuPinEffect%03d", manager);
    else
        LoadEffects(self, "PauseMenuPinEffect_StandardCount", "PauseMenuPinEffect_Standard%03d", "PauseMenuPinEffect%03d", manager);
}
#endif

#ifdef RANGE_SceneUILoadQuestEffects
void LoadQuestEffects(MenuEffects* self, ArchiveManager* manager) {
    if (platform->Widescreen())
        LoadEffects(self, "PauseMenuQuestEffectCount", "PauseMenuQuestEffect%03d", "PauseMenuQuestEffect%03d", manager);
    else
        LoadEffects(self, "PauseMenuQuestEffect_StandardCount", "PauseMenuQuestEffect_Standard%03d", "PauseMenuQuestEffect%03d", manager);
}
#endif

#ifdef RANGE_SceneUIUnloadMainEffects
void UnloadMainEffects(MenuEffects* self, ArchiveManager* manager) {
    UnloadEffects(self, "MainMenuEffectCount", "MainMenuEffect%03d", manager);
}
#endif

#ifdef RANGE_SceneUILoadMainEffects
void LoadMainEffects(MenuEffects* self, ArchiveManager* manager) {
    if (platform->Widescreen())
        LoadEffects(self, "MainMenuEffectCount", "MainMenuEffect%03d", "MainMenuEffect%03d", manager);
    else
        LoadEffects(self, "MainMenuEffect_StandardCount", "MainMenuEffect_Standard%03d", "MainMenuEffect%03d", manager);
}
#endif

#ifdef RANGE_SceneUILoadEffects
void LoadEffects(MenuEffects*, const char* key, const char* source, const char* target, ArchiveManager* manager) {
    ArchiveManager* sourceManager = manager;
    int count = GetSetting(settings, key, "0", lower, upper)->value;
    LoadRequest request;
    InitLoad(&request);
    for (int i = 0; i < count; ++i) {
        char text[128];
        Effect* effect;
        Format(text, 64, source, i);
        const char* path = GetSetting(settings, text, "", lower, upper)->text;
        Name asset = {Intern(GetAssetName(path, 0, 0))};
        SetAssetName(&request, asset);
        ReleaseName(&asset);
        if (sourceManager->Load(&request)) {
            ReadEffect(&request, &effect);
            if (effect) {
                Format(text, 64, target, i);
                Name name = {Intern(text)};
                bool added = AddEffect(effectManager, name, effect);
                ReleaseName(&name);
                if (added) FinishEffect(effect);
            }
        }
    }
    ClearLoad(&request, -1);
}
#endif

#ifdef RANGE_SceneUIUnloadEffects
void UnloadEffects(MenuEffects*, const char* key, const char* target, ArchiveManager*) {
    int count = GetSetting(settings, key, "0", lower, upper)->value;
    char text[128];
    for (int i = 0; i < count; ++i) {
        Format(text, 64, target, i);
        Name name = {Intern(text)};
        RemoveEffect(effectManager, name);
        ReleaseName(&name);
    }
}
#endif
}
