#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

struct PhysicsWorld;
struct Phantom;
struct PhysicsContext {
    void* unknown;
    PhysicsWorld* simulation;
};
struct SceneWorld : World {
    char unknown6C[0x2C];
    PhysicsContext* physics;
};
struct PhysicsPhantomComponent : Unresolved<0x310, 0x318, ComponentProperties> {
    virtual void AddHavokSystemToWorld(PhysicsWorld*) = 0;

    char unknown2C[4];
    Phantom* phantom;
    void* shape;
    char unknown38[4];
    Name firstName;
    Name secondName;
    char unknown44[0x10];
    bool enabled;
    bool inWorld;
};

extern "C" {
extern World* world;
extern PropertyDescriptor* phantomProperties[];
void CreateOrLoadShapePhantom(PhysicsPhantomComponent*, EntityView*, void*, void*);
void UpdateSize(PhysicsPhantomComponent*, EntityView*);
void* FindSplineFollower(JPSGeneralEntity*);
void* FindRotator(JPSGeneralEntity*);
void* FindAnimationComponentGB(JPSGeneralEntity*);
void AddPhantom(PhysicsWorld*, Phantom*);
void RemovePhantom(PhysicsWorld*, Phantom*);

#ifdef RANGE_PhantomSetup
void PreparePhantom(PhysicsPhantomComponent* self, EntityView*, void* errors, void* assets) {
    self->ReadName(&phantomProperties[2]->fields[0], &self->firstName, 0);
    self->ReadName(&phantomProperties[3]->fields[0], &self->secondName, 0);
    CreateOrLoadShapePhantom(self, self->owner, errors, assets);
    if (self->shape) UpdateSize(self, self->owner);
    self->inWorld = false;
}

#endif

#ifdef RANGE_PhantomNotify
void NotifyPhantomAdded(PhysicsPhantomComponent* self) {
    self->AddHavokSystemToWorld(static_cast<SceneWorld*>(world)->physics->simulation);
    if (FindSplineFollower(self->owner)) self->enabled = true;
    else if (FindRotator(self->owner)) self->enabled = true;
    else if (FindAnimationComponentGB(self->owner)) self->enabled = true;
}
#endif

#ifdef RANGE_PhantomMembership
void AddHavokSystemToWorld(PhysicsPhantomComponent* self, PhysicsWorld* simulation) {
    if (simulation && self->phantom && !self->inWorld) {
        AddPhantom(simulation, self->phantom);
        self->inWorld = true;
    }
}

void RemoveHavokSystemFromWorld(PhysicsPhantomComponent* self, PhysicsWorld* simulation) {
    if (simulation && self->phantom && self->inWorld) {
        RemovePhantom(simulation, self->phantom);
        self->inWorld = false;
    }
}
#endif
}
