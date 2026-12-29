#include "Entities/GeneralEntityView.h"

struct SceneObject;
struct PropertySlot { unsigned state[2]; };
struct SceneModel {
    const char* primary;
    unsigned references;
    const char* secondary;
    char unknown0C[16];
    JPSGeneralEntity* owner;
    char unknown20[12];
    const char* listener;
    bool pending;
    PropertySlot slots[4];
    unsigned char flags[4];
    SceneObject* object;
    void* resource;
    float time;
    void* link;
    unsigned char unknown68;
    bool enabled;
    void Install(const char* table) {
        primary = table;
        secondary = table + 0x10;
        listener = table + 0x318;
    }
};
struct Camera { char unknown[0x54]; float position[3]; };
struct VisibilityPass { char unknown[12]; Camera* camera; };
struct ModelTag { unsigned id; };
extern "C" {
extern const char modelTable[], sceneTable[], skyboxTable[];
extern char modelName[], modelProperties[], skyboxName[], skyboxProperties[];
extern const float zero;

void InitBase(SceneModel*,void*,void*,int);
void InitBaseWithOwner(SceneModel*,void*,void*,int,void*);
void InitListener(const char**);
void InitSlot0(PropertySlot*);
void InitSlot1(PropertySlot*);
void InitSlot2(PropertySlot*);
void InitSlot3(PropertySlot*);
void InitObject(SceneObject**,int);
void InitResource(void**,int);
void InitLink(void**,int);
void* NiNewObject(unsigned,const ModelTag&);
SceneObject* const& GetSceneObject(SceneModel*);
void SetTranslate(SceneObject*,const float*);
float JPSGeneralEntity_GetTime(JPSGeneralEntity*);
void UpdateTransform(SceneModel*,EntityView*,void*,int,float);
void BuildVisibleSet(SceneModel*,VisibilityPass*,void*);

inline void InitModel(SceneModel* self) {
    InitListener(&self->listener);
    self->Install(modelTable);
    self->pending = false;
    InitSlot0(&self->slots[0]);
    InitSlot1(&self->slots[1]);
    InitSlot2(&self->slots[2]);
    InitSlot3(&self->slots[3]);
    self->flags[0] = 0;
    self->flags[1] = 0;
    self->flags[2] = true;
    self->flags[3] = 0;
    InitObject(&self->object,0);
    InitResource(&self->resource,0);
    self->time = zero;
    InitLink(&self->link,0);
    self->enabled = true;
}

#ifdef RANGE_CreateModel
SceneModel* CreateModel(void*,void* owner) {
    ModelTag tag = {0};
    SceneModel* self = static_cast<SceneModel*>(NiNewObject(sizeof(SceneModel),tag));
    if (self) {
        InitBaseWithOwner(self,modelName,modelProperties,15,owner);
        InitModel(self);
    }
    return self;
}
#endif

#ifdef RANGE_ConstructModel
SceneModel* ConstructModel(SceneModel* self,void* name,void* properties,int count) {
    InitBase(self,name,properties,count);
    InitModel(self);
    self->Install(sceneTable);
    return self;
}
#endif

#ifdef RANGE_ConstructOwnedModel
SceneModel* ConstructOwnedModel(SceneModel* self,void* name,void* properties,int count,void* owner) {
    InitBaseWithOwner(self,name,properties,count,owner);
    InitModel(self);
    self->Install(sceneTable);
    return self;
}
#endif

#ifdef RANGE_ConstructSkybox
SceneModel* ConstructSkybox(SceneModel* self) {
    InitBase(self,skyboxName,skyboxProperties,15);
    InitModel(self);
    self->Install(skyboxTable);
    return self;
}
#endif

#ifdef RANGE_ConstructOwnedSkybox
SceneModel* ConstructOwnedSkybox(SceneModel* self,void* owner) {
    InitBaseWithOwner(self,skyboxName,skyboxProperties,15,owner);
    InitModel(self);
    self->Install(skyboxTable);
    return self;
}
#endif

#ifdef RANGE_SkyboxVisibleSet
void SkyboxVisibleSet(SceneModel* self,VisibilityPass* pass,void* context) {
    if (GetSceneObject(self)) {
        SetTranslate(self->object,pass->camera->position);
        float time = JPSGeneralEntity_GetTime(self->owner);
        UpdateTransform(self,self->owner,context,0,time);
        BuildVisibleSet(self,pass,context);
    }
}
#endif
}
