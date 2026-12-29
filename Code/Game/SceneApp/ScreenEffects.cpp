#include "Components/Dispatch.h"
#include "Name.h"
#include "ReferenceCount.h"

struct EffectType {
    const char* name;
    const EffectType* base;
};
struct EffectObject {
    virtual ~EffectObject();
    virtual void DeleteThis();
    virtual const EffectType* GetType() const;
    unsigned refs;

    bool IsKindOf(const EffectType* type) const {
        for (const EffectType* current = GetType(); current; current = current->base)
            if (current == type) return true;
        return false;
    }
};
inline EffectObject* Cast(const EffectType* type, EffectObject* object) {
    if (!object) return 0;
    return object->IsKindOf(type) ? object : 0;
}
struct EffectController : Unresolved<0x14, 0x48, EffectObject> {
    virtual void Start(float) = 0;
    virtual void Stop() = 0;
    char unknown08[0x28];
    EffectController* next;
};
struct EffectScene : EffectObject {
    char unknown08[4];
    EffectController* controllers;
};
struct EffectParticles : EffectScene {
    char unknown10[0x1F0];
    int count;
    char unknown204[0x58];
    float* values;
};
struct SceneRef {
    EffectScene* scene;
    ~SceneRef() {
        if (scene) {
            bool enabled = OSDisableInterrupts() != 0;
            unsigned remaining = --scene->refs;
            OSRestoreInterrupts(enabled);
            if (!remaining) scene->DeleteThis();
        }
    }
};
struct EffectNode : Unresolved<0x14, 0x88, EffectScene> {
    virtual void Attach(EffectScene*, bool) = 0;
    virtual SceneRef Detach(EffectScene*) = 0;
    char unknown10[0xA0];
    EffectScene** children;
    unsigned short capacity, size, count;
    EffectScene* Child(unsigned i) {
        return size <= i ? 0 : children[i];
    }
};
struct EffectClock {
    char unknown00[0x10];
    double time;
    char unknown18[8];
    double realTime;
};
struct EffectHandle {
    unsigned id;
};
struct ScreenEffect {
    EffectHandle handle;
    unsigned x, y;
};
struct EffectMap {
    struct Entry {
        Entry* next;
        unsigned id;
        ScreenEffect* effect;
    };
    virtual void Unknown08();
    virtual void Set(Entry*, unsigned, ScreenEffect*);
    virtual void Clear(Entry*);
    virtual Entry* NewEntry();
    virtual void Delete(Entry*);
};
struct EffectTable : EffectMap {
    unsigned bucketCount;
    Entry** buckets;
    unsigned count;

    bool Find(unsigned id, ScreenEffect*& value) const {
        for (Entry* entry = buckets[id % bucketCount]; entry; entry = entry->next) {
            if (id == entry->id) {
                value = entry->effect;
                return true;
            }
        }
        return false;
    }

    void Insert(unsigned id, ScreenEffect* value) {
        unsigned bucket = id % bucketCount;
        Entry* entry = buckets[bucket];
        while (entry) {
            if (id == entry->id) {
                entry->effect = value;
                return;
            }
            entry = entry->next;
        }
        entry = NewEntry();
        Set(entry, id, value);
        entry->next = buckets[bucket];
        buckets[bucket] = entry;
        ++count;
    }

    void Remove(unsigned id) {
        unsigned bucket = id % bucketCount;
        Entry* previous = buckets[bucket];
        if (!previous) return;
        if (id == previous->id) {
            buckets[bucket] = previous->next;
            Clear(previous);
            Delete(previous);
            --count;
            return;
        }
        Entry* current = previous->next;
        while (current && id != current->id) {
            previous = current;
            current = current->next;
        }
        if (current) {
            previous->next = current->next;
            Clear(current);
            Delete(current);
            --count;
        }
    }

    Entry* First() const {
        for (unsigned i = 0; i < bucketCount; ++i)
            if (buckets[i]) return buckets[i];
        return 0;
    }

    void Next(Entry*& pos, unsigned& key, ScreenEffect*& value) const {
        Entry* entry = pos;
        key = entry->id;
        value = entry->effect;
        if (entry->next) {
            pos = entry->next;
            return;
        }
        unsigned i = entry->id % bucketCount;
        for (++i; i < bucketCount; ++i) {
            entry = buckets[i];
            if (entry) {
                pos = entry;
                return;
            }
        }
        pos = 0;
    }

    void RemoveAll() {
        for (unsigned i = 0; i < bucketCount; ++i) {
            while (buckets[i]) {
                Entry* entry = buckets[i];
                buckets[i] = buckets[i]->next;
                Clear(entry);
                Delete(entry);
            }
        }
        count = 0;
    }
};
struct EffectDisplay {
    char unknown00[0x14];
    EffectNode* layers[4];
    char unknown24[0x18];
    char camera[0x124];
    EffectTable active;
    EffectScene* pausedReal[16];
    EffectScene* pausedGame[16];
    unsigned realCount, gameCount;
};
struct EffectString { char* text; };

extern "C" {
extern const EffectType nodeType, particlesType, emitterType;
extern const float zero;
extern EffectClock* gameClock;
extern void* effectManager;
EffectScene* GetEffect(void*, const EffectHandle&);
void LoadScene(EffectHandle*, void*, const Name&);
void StartAnimations(EffectScene*, float);
void UnloadScene(void*, const EffectHandle&);
void* NiNewObject(unsigned, void**);
void NiDeleteObject(void*, unsigned);
void PositionEffect(EffectDisplay*, const EffectHandle&, unsigned, unsigned);
void UpdateScene(EffectNode*, float, bool);
void UpdateRoot(EffectNode*, float, bool);
void ClearParticles(EffectScene*);
void StartEmitters(EffectScene*);
void StopEmitters(EffectScene*);
void MoveEffect(EffectDisplay*, unsigned, unsigned, unsigned);
void AttachEffect(EffectHandle*, EffectDisplay*, const Name&, int);
ScreenEffect* SpawnEffect(EffectDisplay*, unsigned, const Name&, int);
void DetachEffect(EffectDisplay*, EffectHandle&);
void DespawnEffect(EffectDisplay*, unsigned);
int strcmp(const char*, const char*);
int Scan(const char*, const char*, ...);
void MakeString(EffectString*, const char*);
const char* StringText(EffectString*);
void DestroyString(EffectString*, int);

#ifdef RANGE_ScreenClearParticles
void ClearParticles(EffectScene* scene) {
    EffectParticles* system = static_cast<EffectParticles*>(Cast(&particlesType, scene));
    if (system) {
        int count = system->count;
        float* values = system->values;
        for (int i = 0; i < count && values; ++i) values[i] = zero;
    }
    EffectNode* node = static_cast<EffectNode*>(Cast(&nodeType, scene));
    if (node) {
        for (unsigned i = 0; i < node->size; ++i) {
            EffectScene* child = node->Child(i);
            if (child) ClearParticles(child);
        }
    }
}
#endif

#ifdef RANGE_ScreenStopEmitters
void StopEmitters(EffectScene* scene) {
    for (EffectController* item = scene->controllers; item; item = item->next)
        if (Cast(&emitterType, item)) item->Stop();
    EffectNode* node = static_cast<EffectNode*>(Cast(&nodeType, scene));
    if (node) {
        unsigned count = node->count;
        for (unsigned i = 0; i < count; ++i) StopEmitters(node->Child(i));
    }
}
#endif

#ifdef RANGE_ScreenStartEmitters
void StartEmitters(EffectScene* scene) {
    for (EffectController* item = scene->controllers; item; item = item->next) {
        EffectObject* emitter = Cast(&emitterType, item);
        float time = gameClock->time;
        if (emitter) item->Start(time);
    }
    EffectNode* node = static_cast<EffectNode*>(Cast(&nodeType, scene));
    if (node) {
        unsigned count = node->count;
        for (unsigned i = 0; i < count; ++i) StartEmitters(node->Child(i));
    }
}
#endif

#ifdef RANGE_ScreenStopEffect
void StopEffect(EffectDisplay* self, unsigned id, bool clear) {
    ScreenEffect* effect;
    if (self->active.Find(id, effect)) {
        EffectScene* scene = GetEffect(effectManager, effect->handle);
        StopEmitters(scene);
        if (clear) ClearParticles(scene);
    }
}
#endif

#ifdef RANGE_ScreenStartEffect
void StartEffect(EffectDisplay* self, unsigned id) {
    ScreenEffect* effect;
    if (self->active.Find(id, effect))
        StartEmitters(GetEffect(effectManager, effect->handle));
}
#endif

inline ScreenEffect* SpawnNamed(EffectDisplay* self, const unsigned& id, EffectString& asset, const int& layer) {
    Name name = {Intern(StringText(&asset))};
    ScreenEffect* effect = SpawnEffect(self, id, name, layer);
    ReleaseName(&name);
    return effect;
}

#ifdef RANGE_ScreenEffectCommand
void EffectCommand(EffectDisplay* self, const char* command, const char* args) {
    if (strcmp(command, "UPDATE_EFFECT") == 0) {
        unsigned id = 0;
        float x = zero, y = zero;
        Scan(args, "%d %f %f", &id, &x, &y);
        MoveEffect(self, id, unsigned(x), unsigned(y));
    } else if (strcmp(command, "SPAWN_EFFECT") == 0) {
        unsigned id = 0;
        float x = zero, y = zero;
        int layer = 0;
        char path[256];
        Scan(args, "%d %f %f %d %s", &id, &x, &y, &layer, path);
        EffectString asset;
        MakeString(&asset, path);
        ScreenEffect* effect = SpawnNamed(self, id, asset, layer);
        if (effect) {
            effect->x = unsigned(x);
            effect->y = unsigned(y);
        }
        DestroyString(&asset, -1);
    } else if (strcmp(command, "DESPAWN_EFFECT") == 0) {
        unsigned id = 0;
        Scan(args, "%d", &id);
        DespawnEffect(self, id);
    } else if (strcmp(command, "STOP_EMITTERS") == 0) {
        unsigned id = 0;
        Scan(args, "%d", &id);
        ScreenEffect* effect;
        if (self->active.Find(id, effect))
            StopEmitters(GetEffect(effectManager, effect->handle));
    } else if (strcmp(command, "START_EMITTERS") == 0) {
        unsigned id = 0;
        Scan(args, "%d", &id);
        ScreenEffect* effect;
        if (self->active.Find(id, effect))
            StartEmitters(GetEffect(effectManager, effect->handle));
    }
}
#endif

#ifdef RANGE_ScreenMoveEffect
void MoveEffect(EffectDisplay* self, unsigned id, unsigned x, unsigned y) {
    ScreenEffect* effect;
    if (self->active.Find(id, effect)) {
        effect->x = x;
        effect->y = y;
    }
}
#endif

#ifdef RANGE_ScreenAttachEffect
void AttachEffect(EffectHandle* out, EffectDisplay* self, const Name& name, int layer) {
    LoadScene(out, effectManager, name);
    if (out->id) {
        EffectScene* scene = GetEffect(effectManager, *out);
        StartAnimations(scene, gameClock->time);
        switch (layer) {
        case 0: self->layers[0]->Attach(scene, true); break;
        case 1: self->layers[1]->Attach(scene, true); break;
        case 2: self->layers[2]->Attach(scene, true); break;
        case 3: self->layers[3]->Attach(scene, true); break;
        }
    }
}
#endif

#ifdef RANGE_ScreenSpawnEffect
ScreenEffect* SpawnEffect(EffectDisplay* self, unsigned id, const Name& name, int layer) {
    ScreenEffect* effect = 0;
    if (self->active.Find(id, effect)) return 0;
    EffectHandle handle;
    AttachEffect(&handle, self, name, layer);
    if (handle.id) {
        GetEffect(effectManager, handle);
        void* allocator = 0;
        effect = static_cast<ScreenEffect*>(NiNewObject(sizeof(ScreenEffect), &allocator));
        if (effect) effect->handle.id = 0;
        effect->x = 0;
        effect->y = 0;
        effect->handle = handle;
        self->active.Insert(id, effect);
    }
    return effect;
}
#endif

#ifdef RANGE_ScreenDetachEffect
void DetachEffect(EffectDisplay* self, EffectHandle& handle) {
    if (handle.id) {
        EffectScene* scene = GetEffect(effectManager, handle);
        self->layers[0]->Detach(scene);
        self->layers[1]->Detach(scene);
        self->layers[2]->Detach(scene);
        self->layers[3]->Detach(scene);
        UnloadScene(effectManager, handle);
    }
}
#endif

#ifdef RANGE_ScreenPauseEffects
void PauseEffects(EffectDisplay* self) {
    if (self->gameCount == 15 || self->realCount == 15) return;
    for (unsigned i = 0; i < self->layers[1]->count; ++i) {
        EffectScene* child = self->layers[1]->Child(i);
        self->layers[1]->Detach(child);
        self->layers[0]->Attach(child, false);
        self->pausedGame[self->gameCount] = child;
        ++self->gameCount;
        if (self->gameCount == 15) break;
    }
    for (unsigned i = 0; i < self->layers[3]->count; ++i) {
        EffectScene* child = self->layers[3]->Child(i);
        self->layers[3]->Detach(child);
        self->layers[2]->Attach(child, false);
        self->pausedReal[self->realCount] = child;
        ++self->realCount;
        if (self->realCount == 15) break;
    }
}
#endif

#ifdef RANGE_ScreenResumeEffects
void ResumeEffects(EffectDisplay* self) {
    for (unsigned i = 0; i < self->layers[0]->count && self->gameCount; ++i) {
        EffectScene* child = self->layers[0]->Child(i);
        for (unsigned j = 0; j < self->gameCount; ++j) {
            if (child == self->pausedGame[j]) {
                self->layers[0]->Detach(child);
                self->layers[1]->Attach(child, false);
                break;
            }
        }
    }
    self->gameCount = 0;
    for (unsigned i = 0; i < self->layers[2]->count && self->realCount; ++i) {
        EffectScene* child = self->layers[2]->Child(i);
        for (unsigned j = 0; j < self->realCount; ++j) {
            if (child == self->pausedReal[j]) {
                self->layers[2]->Detach(child);
                self->layers[3]->Attach(child, false);
                break;
            }
        }
    }
    self->realCount = 0;
}
#endif

#ifdef RANGE_ScreenClearEffects
void ClearEffects(EffectDisplay* self) {
    EffectTable::Entry* pos = self->active.First();
    while (pos) {
        ScreenEffect* effect;
        unsigned key;
        self->active.Next(pos, key, effect);
        EffectHandle handle = effect->handle;
        DetachEffect(self, handle);
        NiDeleteObject(effect, sizeof(ScreenEffect));
    }
    self->active.RemoveAll();
}
#endif

#ifdef RANGE_ScreenDespawnEffect
void DespawnEffect(EffectDisplay* self, unsigned id) {
    ScreenEffect* effect;
    if (self->active.Find(id, effect)) {
        EffectHandle handle = effect->handle;
        DetachEffect(self, handle);
        self->active.Remove(id);
        NiDeleteObject(effect, sizeof(ScreenEffect));
    }
}
#endif

#ifdef RANGE_ScreenUpdateEffects
void UpdateEffects(EffectDisplay* self) {
    EffectTable::Entry* pos = self->active.First();
    while (pos) {
        ScreenEffect* effect;
        unsigned key;
        self->active.Next(pos, key, effect);
        EffectHandle handle = effect->handle;
        PositionEffect(self, handle, effect->x, effect->y);
    }
    float game = gameClock->time;
    float real = gameClock->realTime;
    UpdateScene(self->layers[0], game, true);
    UpdateRoot(self->layers[2], real, true);
    UpdateScene(self->layers[2], real, true);
    UpdateScene(self->layers[1], game, true);
    UpdateRoot(self->layers[3], real, true);
    UpdateScene(self->layers[3], real, true);
}
#endif
}
struct EffectTimer {
    virtual void Reset(float);
    virtual float Elapsed();
};
struct EffectTime : EffectTimer {
    char unknown04[12];
};
struct EffectRenderer {
    char unknown00[8];
    EffectObject* target;
    void SetTarget(EffectObject* object) {
        EffectObject* previous = target;
        if (previous != object) {
            if (previous && !DecrementReference(previous->refs)) previous->DeleteThis();
            target = object;
            if (object) IncrementReference(object->refs);
        }
    }
};
struct EffectList {
    void* data;
    int count, capacity, growBy;
};
struct EffectPass {
    const void* dispatch;
    char unknown04[8];
    void* first;
    void* second;
    float viewport[4];
    int fields[6];
    float color[4];
    Name name;
    EffectObject* target;
    EffectObject* root;
    char culler[0x9C];
    EffectList visible;
    float cullTime, renderTime;
    char unknown10C[4];
    EffectTime timer;
    bool enabled;
};

extern "C" {
extern EffectRenderer* renderer;
extern EffectDisplay* display;
extern const char passTable[], effectTable[], timerTable[], defaultName[];
extern const float one;
void InitBase(EffectPass*);
void InitFirst(void*, int);
void InitSecond(void*, int);
void InitViewport(void*, float, float, float, float);
void InitColor(void*, float, float, float, float);
void InitName(Name*, const char*);
void SetFirst(EffectPass*, bool);
void SetSecond(EffectPass*, bool);
void SetThird(EffectPass*, bool);
void InitCuller(void*, void*, int);
void Reserve(EffectList*, unsigned);
void InitTimer(void*);
void ReleaseArray(void*);
void DestroyCuller(void*, int);
void DestroyName(Name*, int);
void DestroySecond(void*, int);
void DestroyFirst(void*, int);
void DestroyBase(EffectPass*, int);
void Cull(void*, EffectObject*, void*, EffectList*, bool);
void Render(void*, EffectList*);

#ifdef RANGE_ScreenInitPass
EffectPass* InitPass(EffectPass* self, EffectObject** root, EffectObject* target) {
    InitBase(self);
    self->dispatch = passTable;
    InitFirst(&self->first, 0);
    InitSecond(&self->second, 0);
    InitViewport(self->viewport, zero, one, one, zero);
    for (int i = 0; i < 6; ++i) self->fields[i] = 0;
    InitColor(self->color, zero, zero, zero, zero);
    InitName(&self->name, defaultName);
    SetFirst(self, true);
    SetSecond(self, true);
    SetThird(self, false);
    self->dispatch = effectTable;
    self->target = target;
    if (target) IncrementReference(target->refs);
    EffectObject* scene = *root;
    self->root = scene;
    if (scene) IncrementReference(scene->refs);
    InitCuller(self->culler, 0, 0);
    self->visible.data = 0;
    self->visible.count = 0;
    self->visible.capacity = 0;
    self->visible.growBy = 1024;
    Reserve(&self->visible, 1024);
    InitTimer(&self->timer);
    *reinterpret_cast<const void**>(&self->timer) = timerTable;
    self->enabled = true;
    return self;
}
#endif

inline void ReleasePassRef(EffectObject** slot) {
    if (slot) {
        EffectObject* object = *slot;
        if (object && !DecrementReference(object->refs)) object->DeleteThis();
    }
}

#ifdef RANGE_ScreenDestroyPass
EffectPass* DestroyPass(EffectPass* self, int deleting) {
    if (self) {
        if (&self->visible) ReleaseArray(self->visible.data);
        DestroyCuller(self->culler, -1);
        ReleasePassRef(&self->root);
        ReleasePassRef(&self->target);
        if (self) {
            DestroyName(&self->name, -1);
            DestroySecond(&self->second, -1);
            DestroyFirst(&self->first, -1);
            DestroyBase(self, 0);
        }
        if (deleting > 0) NiDeleteObject(self, 0x128);
    }
    return self;
}
#endif

#ifdef RANGE_ScreenRenderPass
void RenderPass(EffectPass* self) {
    if (!self->enabled) {
        self->cullTime = zero;
        self->renderTime = zero;
        return;
    }
    self->timer.Reset(zero);
    Cull(display->camera, self->root, self->culler, &self->visible, true);
    self->cullTime = self->timer.Elapsed();
    self->timer.Reset(zero);
    EffectObject* previous = renderer->target;
    if (previous) IncrementReference(previous->refs);
    renderer->SetTarget(self->target);
    Render(display->camera, &self->visible);
    renderer->SetTarget(previous);
    if (previous && !DecrementReference(previous->refs)) previous->DeleteThis();
    self->renderTime = self->timer.Elapsed();
}
#endif
}
