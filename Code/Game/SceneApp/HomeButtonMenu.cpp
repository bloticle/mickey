#include "Input/InputManager.h"
#include "MenuMemory.h"

typedef void (*Callback)();
struct RemoteReading {
    char unknown00[0x20];
    float x, y;
    char unknown28[0x36];
    signed char points;
    char unknown5F[0x91];
};
struct Remote {
    RemoteReading* reading;
    float x, y;
    int extension;
};
struct AssetBlock {
    char* data;
    unsigned capacity, used;
    void* Take(unsigned bytes) {
        char* result = data + used;
        used += bytes;
        return result;
    }
};
struct File { char unknown00[0x48]; };
struct Icon;
struct HomeMenu {
    char unknown00[4];
    bool enabled, widescreen;
    bool restoreFeedback;
    char unknown07;
    char config[0x40];
    Remote controllers[4];
    RemoteReading readings[4];
    AssetBlock main, shared;
    void* firstFrame;
    void* secondFrame;
    void* currentFrame;
    void* sounds;
    void* soundBuffer;
    File files[8];
    int fileCount;
    bool reset, power;
    Callback resetCallback, powerCallback;
    void* icon;
    char unknown6C8[4];
    Icon* displayIcon;
    unsigned long long iconTime;
    bool pendingIcon, dedicated, backedUp;
    void* backup;
    SavedMemory saved;
};
struct DiscError {
    unsigned unknown00;
    void* heap;
    SavedMemory saved;
    Callback onClose;
};

extern "C" {
extern const float zero;
extern HomeMenu* homeMenu;
extern DiscError* errorManager;
extern void *otherSystem, *pauseSystem;
extern char graphicsSystem[];
extern char* sharedMemory;
InputManager* GetInput();
void OverrideFeedback(InputManager*, bool);
void SuspendSystem(void*);
void ResumeSystem(void*);
void AudioSuspend();
void AudioPause();
void AudioResume();
void AudioUnpause();
void SetPaused(void*, bool);
int GetThread();
void* FindGraphics(void*, int);
void SyncGraphics(void*);
void GXWait();
char* GetMainBlock(void*);
unsigned GetBlockSize(void*);
char* Allocate(unsigned, int, unsigned*);
void Free(void*);
unsigned Available(int);
void SaveBlock(SavedMemory*, void*, unsigned, const char*);
void RestoreBlock(SavedMemory*);
void WaitFile(File*, int);
void Pump();
void CloseFile(File*);
void StartSound(void*, void*, unsigned);
void SoundMode(int);
void* memcpy(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
void CreateMenu(void*);
void InitMenu();
void EnableMenu(int);
int MenuTick(Remote*);
void MenuUpdate();
void MenuDraw();
void SetupGraphics(HomeMenu*);
void CopyFrame(void*, bool);
void SetFrame(void*);
void FlushVideo();
void WaitVideo();
Callback GetReset();
Callback GetPower();
void SetReset(Callback);
void SetPower(Callback);
bool GetAudioState();
void DestroyHeap(void*);
void* HeapAlloc(void*, unsigned, int);
void HeapFree(void*, void*);
void ReserveMemory(HomeMenu*);
void InitControllers(HomeMenu*);
void SetupHome(HomeMenu*);
void LoadSound(HomeMenu*);
void WaitAssets(HomeMenu*);
void PlaySound(HomeMenu*);
void InstallCallbacks(HomeMenu*);
void ReadControllers(HomeMenu*);
void CheckExit(HomeMenu*);
void* AllocateAsset(HomeMenu*, unsigned, int);
void* ReadAsset(HomeMenu*, const char*, unsigned*, int);
void OnReset();
void OnPower();

inline void SyncRenderThread() {
    SyncGraphics(FindGraphics(graphicsSystem, GetThread()));
}

#ifdef RANGE_SceneUIEndDiscError
void EndDiscError() {
    DiscError* error = errorManager;
    DestroyHeap(error->heap);
    RestoreBlock(&error->saved);
    if (error->onClose) error->onClose();
    if (!GetAudioState()) {
        AudioResume();
        AudioUnpause();
    }
    SyncRenderThread();
    SetPaused(otherSystem, false);
}
#endif

#ifdef RANGE_SceneUIAllocateError
void* AllocateError(unsigned size, int alignment) {
    return HeapAlloc(errorManager->heap, size, alignment);
}
#endif

#ifdef RANGE_SceneUIFreeError
void FreeError(void* ptr) {
    HeapFree(errorManager->heap, ptr);
}
#endif

#ifdef RANGE_SceneUIBeginHome
void BeginHome(HomeMenu* self) {
    if (!self->dedicated) {
        AudioSuspend();
        AudioPause();
    }
    ReserveMemory(self);
    InitControllers(self);
    SetupHome(self);
    LoadSound(self);
    WaitAssets(self);
    Pump();
    SetupGraphics(self);
    CreateMenu(self->config);
    InitMenu();
    EnableMenu(1);
    PlaySound(self);
    InstallCallbacks(self);
}
#endif

#ifdef RANGE_SceneUIUpdateHome
bool UpdateHome(HomeMenu* self) {
    ReadControllers(self);
    CheckExit(self);
    MenuUpdate();
    return MenuTick(self->controllers) >= 0;
}
#endif

inline void CopyMemory(void* destination, unsigned capacity, const void* source, unsigned bytes) {
    if (capacity >= bytes) memcpy(destination, source, bytes);
}

#ifdef RANGE_SceneUIReserveMemory
void ReserveMemory(HomeMenu* self) {
    SuspendSystem(pauseSystem);
    GXWait();
    void* graphics = FindGraphics(graphicsSystem, GetThread());
    self->main.data = GetMainBlock(graphics);
    self->main.capacity = GetBlockSize(graphics);
    self->main.used = 0;
    self->shared.capacity = 0x80000;
    if (self->dedicated) {
        unsigned tag = 17;
        self->shared.data = Allocate(self->shared.capacity, 32, &tag);
    } else {
        self->shared.data = sharedMemory;
        unsigned available = Available(1);
        self->backedUp = false;
        if (available > 2 * self->shared.capacity) {
            unsigned tag = 17;
            self->backup = Allocate(self->shared.capacity, 32, &tag);
            CopyMemory(self->backup, self->shared.capacity, self->shared.data, self->shared.capacity);
            self->backedUp = true;
        }
        if (!self->backedUp)
            SaveBlock(&self->saved, self->shared.data, self->shared.capacity, "Bink");
    }
    unsigned offset = reinterpret_cast<unsigned>(self->shared.data) & 31;
    if (offset) self->shared.used = 32 - offset;
    else self->shared.used = 0;
}
#endif

#ifdef RANGE_SceneUIReleaseMemory
void ReleaseMemory(HomeMenu* self) {
    if (self->dedicated) Free(self->shared.data);
    else if (self->backedUp) {
        CopyMemory(self->shared.data, self->shared.capacity, self->backup, self->shared.capacity);
        Free(self->backup);
        self->backup = 0;
        self->backedUp = false;
    } else RestoreBlock(&self->saved);
    self->shared.data = 0;
    self->shared.capacity = 0;
    self->shared.used = 0;
    self->main.data = 0;
    self->main.capacity = 0;
    self->main.used = 0;
    WaitVideo();
    ResumeSystem(pauseSystem);
}
#endif

#ifdef RANGE_SceneUIAllocateAsset
void* AllocateAsset(HomeMenu* self, unsigned bytes, int source) {
    switch (source) {
    case 2: {
        unsigned tag = 0;
        return Allocate(bytes, 32, &tag);
    }
    case 1: return self->shared.Take(bytes);
    default: return self->main.Take(bytes);
    }
}
#endif

#ifdef RANGE_SceneUIWaitAssets
void WaitAssets(HomeMenu* self) {
    for (int i = 0; i < self->fileCount; ++i) {
        WaitFile(&self->files[i], 0);
        Pump();
        CloseFile(&self->files[i]);
    }
    self->fileCount = 0;
}
#endif

#ifdef RANGE_SceneUILoadSound
void LoadSound(HomeMenu* self) {
    self->sounds = ReadAsset(self, "Nintendo/HomeButton2/HomeButtonSe.arc", 0, 0);
    self->soundBuffer = AllocateAsset(self, 0x18700, 0);
}
#endif

#ifdef RANGE_SceneUIPlaySound
void PlaySound(HomeMenu* self) {
    StartSound(self->sounds, self->soundBuffer, 0x18700);
}
#endif

#ifdef RANGE_SceneUIOnSound
int OnSound(int mode) {
    if (!mode) SoundMode(0);
    return 0;
}
#endif

#ifdef RANGE_SceneUIInitControllers
void InitControllers(HomeMenu* self) {
    InputManager* input = GetInput();
    self->restoreFeedback = !input->overrideFeedback;
    if (self->restoreFeedback) OverrideFeedback(input, true);
    for (int i = 0; i < 4; ++i) {
        self->controllers[i].x = zero;
        self->controllers[i].y = zero;
        self->controllers[i].extension = 0;
    }
}
#endif

#ifdef RANGE_SceneUIRestoreControllers
void RestoreControllers(HomeMenu* self) {
    if (self->restoreFeedback) OverrideFeedback(GetInput(), false);
}
#endif

#ifdef RANGE_SceneUIDrawHome
void DrawHome(HomeMenu* self) {
    MenuDraw();
    CopyFrame(self->currentFrame, true);
    GXWait();
    SetFrame(self->currentFrame);
    FlushVideo();
    WaitVideo();
    if (self->currentFrame == self->firstFrame) self->currentFrame = self->secondFrame;
    else self->currentFrame = self->firstFrame;
}
#endif

#ifdef RANGE_SceneUIInstallCallbacks
void InstallCallbacks(HomeMenu* self) {
    self->resetCallback = GetReset();
    self->powerCallback = GetPower();
    SetReset(OnReset);
    SetPower(OnPower);
}
#endif

#ifdef RANGE_SceneUIRestoreCallbacks
void RestoreCallbacks(HomeMenu* self) {
    SetReset(self->resetCallback);
    SetPower(self->powerCallback);
}
#endif

#ifdef RANGE_SceneUIOnReset
void OnReset() { homeMenu->reset = true; }
#endif
#ifdef RANGE_SceneUIOnPower
void OnPower() { homeMenu->power = true; }
#endif

#ifdef RANGE_SceneUIReleaseIcon
void ReleaseIcon(HomeMenu* self) {
    Free(self->icon);
    self->icon = 0;
}
#endif

#ifdef RANGE_SceneUICheckIcon
void CheckIcon(HomeMenu* self) {
    if (self->iconTime) self->pendingIcon = true;
}
#endif
}

#ifdef RANGE_SceneUIQueueIcon
#include "Components/Dispatch.h"
struct Icon : Unresolved<8, 0xC> {
    virtual void DeleteThis() = 0;
    unsigned references;
};
struct IconNode {
    IconNode* next;
    IconNode* prev;
    Icon* value;
};
struct IconList : Unresolved<8, 0xC> {
    virtual IconNode* Acquire() = 0;
    IconNode* head;
    IconNode* tail;
    unsigned count;
};

extern "C" {
unsigned long long OSGetTime();
int OSDisableInterrupts();
void OSRestoreInterrupts(bool);
void QueueIcon(HomeMenu* self, IconList* icons) {
    if (self->icon && (!self->iconTime || self->pendingIcon)) {
        self->iconTime = OSGetTime();
        if (self->pendingIcon) self->pendingIcon = false;
        else {
            IconNode* node = icons->Acquire();
            Icon* old = node->value;
            if (old != self->displayIcon) {
                if (old) {
                    bool enabled = OSDisableInterrupts() != 0;
                    unsigned remaining = --old->references;
                    OSRestoreInterrupts(enabled);
                    if (!remaining) old->DeleteThis();
                }
                Icon* icon = node->value = self->displayIcon;
                if (icon) {
                    bool enabled = OSDisableInterrupts() != 0;
                    ++icon->references;
                    OSRestoreInterrupts(enabled);
                }
            }
            node->next = 0;
            node->prev = icons->tail;
            if (icons->tail) icons->tail->next = node;
            else icons->head = node;
            icons->tail = node;
            ++icons->count;
        }
    }
}
}
#endif
