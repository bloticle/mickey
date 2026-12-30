#include "CachedObject.h"
#include "Entities/GeneralEntityView.h"

struct ParticleSettings {
    char unknown00[0xBF0];
    PropertyDescriptor* properties[8];
    char unknownC10[12];
    Name component;
    char unknownC20[12];
    Name display;
    char unknownC30[0x40];
    CachedSetting radius;
    CachedSetting bounce;
    CachedSetting lifespan;
    CachedSetting duration;
};
struct ParticleTuning {
    float zero, low, high;
};
struct ParticleSetting : CachedObject {
    char unknown08[0x14];
    float value;
};
struct ParticleOwner : Unresolved<0x1F0,0x2C4,NamedComponent> {
    virtual PropertyByte ReadObject(const Name*,void**,unsigned) = 0;
};
struct Emitter;
struct ParticleSystemController {
    const char* primary;
    unsigned references;
    const char* secondary;
    char unknown0C[0x10];
    ParticleOwner* owner;
    char unknown20[12];
    bool active;
    Emitter** emitters;
    unsigned short count;
    unsigned short capacity;
    int pending, removalFrames;
    bool flag40, removing;
    CachedObject* model;
    CachedObject* animation;
    char unknown4C[4];
    float restartMultiplier, restartDelay;
    bool stopIndividually;
    int countdown;
};

extern "C" {
extern ParticleSettings registry;
extern const ParticleTuning tuning;
extern void* settings;
void SetField(Name*,const char*);
ParticleSetting* FindSetting(void*,const char*,const char*,float,float);
void AddCollider(Emitter*,void*,float,float,float,float);
void CollectEmitters(ParticleSystemController*,void*);
extern const Name modelName;
void* GetTransform(EntityView*);
void ResetTransform(void*);
CachedObject* GetModel(EntityView*);
CachedObject* GetAnimation(EntityView*);
void RefreshModel(CachedObject*);

inline void Assign(CachedObject*& slot, CachedObject* next) {
    if (slot != next) {
        CachedObject* old = slot;
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        slot = next;
        if (slot)
            IncrementReference(slot->references);
    }
}

inline void ClearName(Name& name) {
    if (name.text) {
        Name old = name;
        name.text = Intern(0);
        ReleaseName(&old);
    }
}

#ifdef RANGE_ReleaseParticleSettings
void ReleaseParticleSettings() {
    ParticleSettings& r = registry;
    ClearCached(r.radius.object);
    ClearCached(r.bounce.object);
    ClearCached(r.lifespan.object);
    ClearCached(r.duration.object);
    PropertyDescriptor* descriptor;
    PropertyDescriptor** descriptors = r.properties;
    for (int i = 0; i < 8; ++i) {
        descriptor = descriptors[i];
        SetField(&descriptor->fields[0],0);
        SetField(&descriptor->fields[1],0);
        SetField(&descriptor->fields[2],0);
        SetField(&descriptor->fields[3],0);
        if (descriptor)
            descriptor->Destroy(1);
    }
    ClearName(r.component);
    ClearName(r.display);
}
#endif

#ifdef RANGE_BindParticleModel
void BindParticleModel(ParticleSystemController* self, EntityView* entity) {
    void* root = 0;
    self->owner->ReadObject(&modelName,&root,0);
    self->count = 0;
    if (root)
        CollectEmitters(self,root);
    void* transform = GetTransform(reinterpret_cast<JPSGeneralEntity*>(self->owner));
    if (transform)
        ResetTransform(transform);
    Assign(self->model,GetModel(entity));
    Assign(self->animation,GetAnimation(entity));
    RefreshModel(self->model);
}
#endif

#ifdef RANGE_AddParticleCollider
void AddParticleCollider(ParticleSystemController* self, void* collider, int skip,
                         float radius, float duration, float lifespan, float bounce) {
    ParticleSettings& r = registry;
    const ParticleTuning& c = tuning;
    if (!r.radius.object) {
        Assign(r.radius.object,FindSetting(settings,"PSCCColliderRadius","0.5",c.low,c.high));
        Assign(r.bounce.object,FindSetting(settings,"PSCCColliderBounce","0.4",c.low,c.high));
        Assign(r.lifespan.object,FindSetting(settings,"PSCCColliderLifeSpanLeft","0.2",c.low,c.high));
        Assign(r.duration.object,FindSetting(settings,"PSCCColliderColliderTime","0.1",c.low,c.high));
    }
    if (radius < c.zero)
        radius = static_cast<ParticleSetting*>(r.radius.object)->value;
    if (bounce < c.zero)
        bounce = static_cast<ParticleSetting*>(r.bounce.object)->value;
    if (duration < c.zero)
        duration = static_cast<ParticleSetting*>(r.duration.object)->value;
    if (lifespan < c.zero)
        lifespan = static_cast<ParticleSetting*>(r.lifespan.object)->value;
    for (int i = 0; i < self->count; ++i) {
        if (i != skip)
            AddCollider(self->emitters[(unsigned short)i],collider,radius,bounce,lifespan,duration);
    }
}
#endif
extern PropertyDescriptor* definitions[8];
extern Name className;
extern const char particleTable[];
extern const float defaultMultiplier;
void FreeEmitters(unsigned*,void*);
void DestroyComponent(ParticleSystemController*,int);
void NiDeleteObject(void*,unsigned);
void* NiNewObject(unsigned,unsigned*);
void InitBase(ParticleSystemController*,Name*,PropertyDescriptor**,int,void*);
void InitEmitters(Emitter***,int);
void InitModel(CachedObject**,int);
void InitAnimation(CachedObject**,int);

#ifdef RANGE_CreateParticleController
ParticleSystemController* CreateParticleController(void*, void* owner) {
    unsigned tag = 0;
    ParticleSystemController* self = static_cast<ParticleSystemController*>(
        NiNewObject(sizeof(ParticleSystemController),&tag));
    if (self) {
        InitBase(self,&className,definitions,8,owner);
        self->primary = particleTable;
        self->secondary = particleTable + 0x10;
        self->active = false;
        InitEmitters(&self->emitters,14);
        self->pending = 0;
        self->removalFrames = 0;
        self->flag40 = false;
        self->removing = false;
        InitModel(&self->model,0);
        InitAnimation(&self->animation,0);
        self->restartMultiplier = defaultMultiplier;
        self->restartDelay = tuning.zero;
        self->stopIndividually = false;
        self->countdown = -1;
    }
    return self;
}
#endif

#ifdef RANGE_DestroyParticleController
ParticleSystemController* DestroyParticleController(ParticleSystemController* self, int deleting) {
    if (self) {
        ReleaseSlot(&self->animation);
        ReleaseSlot(&self->model);
        if (&self->emitters) {
            if (self->emitters) {
                unsigned allocator;
                self->count = 0;
                FreeEmitters(&allocator,self->emitters);
                self->emitters = 0;
            }
            self->capacity = 0;
        }
        DestroyComponent(self,0);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(ParticleSystemController));
    }
    return self;
}
#endif
}
