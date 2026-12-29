#include "Components/Collider.h"
#include "Entities/GeneralEntityView.h"
#include "Entities/EntityHandle.h"

struct PhysicsWorld;
struct RigidBase : Unresolved<8, 0x100> {};
struct RigidLifecycle : Unresolved<0x100, 0x1F0, RigidBase> {};
struct RigidController : Unresolved<0x1F0, 0x2E0, RigidLifecycle> {};
struct RigidEffects : Unresolved<0x2E0, 0x340, RigidController> {
    virtual void SetEffectState(bool, void*, int, int, int) = 0;
};
struct RigidSystem : Unresolved<0x344, 0x360, RigidEffects> {
    virtual void RemoveFromWorld(PhysicsWorld*) = 0;
};
struct RigidRefresh : Unresolved<0x364, 0x394, RigidSystem> {
    virtual void RefreshPhysicsState() = 0;
};
struct RigidPaint : Unresolved<0x398, 0x3A0, RigidRefresh> {
    virtual void HandlePaintThinnerStim(bool, float, const Velocity&, const Velocity&, const Handle&, const Handle&) = 0;
};
struct RigidLayer : Unresolved<0x3A4, 0x3B4, RigidPaint> {
    virtual void RefreshLayer() = 0;
};
struct PhysicsRigidBody : RigidLayer {
    char unknown04[8];
    char component[0x1C];
    JPSGeneralEntity* owner;
    unsigned char disabled : 1;
    unsigned char unknownFlags : 3;
    unsigned char locked : 1;
    char unknown2D[0x2F];
    BodyList* bodies;
    bool dirty;
    bool inWorld;
    char unknown62[2];
    void* resource;
    EntityView* parent;
    char* effect;
    bool pending;
    int savedLayer;
    bool layerOverride;
};

struct ForceMotion : Unresolved<0x50, 0x54, Motion> {
    virtual void ApplyLinearImpulse(const Velocity&) = 0;
    virtual void ApplyPointImpulse(const Velocity&, const Velocity&) = 0;
    virtual void ApplyAngularImpulse(const Velocity&) = 0;
    virtual void ApplyForce(float, const Velocity&) = 0;
    virtual void ApplyForceAtPoint(float, const Velocity&, const Velocity&) = 0;
    virtual void ApplyTorque(float, const Velocity&) = 0;
};

enum MotionType { Keyframed = 4, Fixed = 5 };

extern "C" {
void CopyPosition(const Velocity&, Velocity&);
void GetCenter(EntityView*, Velocity&);
void AddPhysicsSystem(PhysicsWorld*, BodyList*);
void RemovePhysicsSystem(PhysicsWorld*, BodyList*);
void RefreshPhysics(BodyList*, EntityView*, bool);
void UpdateRigidBody(PhysicsRigidBody*, float);
extern const float zero;
extern PropertyDescriptor* rigidProperties[];
int ChangeLayer(PhysicsRigidBody*, int);

#ifdef RANGE_RigidForces
void ApplyLinearImpulseToBodies(PhysicsRigidBody* self, const Velocity& input) {
    if (!self->bodies) return;
    for (int i = 0; i < self->bodies->count; ++i) {
        Body* body = self->bodies->data[i];
        int type = static_cast<unsigned char>(body->motion[8]);
        if (type == Keyframed || type == Fixed) continue;
        Velocity value;
        CopyPosition(input, value);
        ActivateBody(body);
        reinterpret_cast<ForceMotion*>(body->motion)->ApplyLinearImpulse(value);
    }
}

void ApplyPointImpulseToBodies(PhysicsRigidBody* self, const Velocity& input, const Velocity& point) {
    if (!self->bodies) return;
    for (int i = 0; i < self->bodies->count; ++i) {
        Body* body = self->bodies->data[i];
        int type = static_cast<unsigned char>(body->motion[8]);
        if (type == Keyframed || type == Fixed) continue;
        Velocity value, position;
        CopyPosition(input, value);
        CopyPosition(point, position);
        ActivateBody(body);
        reinterpret_cast<ForceMotion*>(body->motion)->ApplyPointImpulse(value, position);
    }
}

void ApplyAngularImpulseToBodies(PhysicsRigidBody* self, const Velocity& input) {
    if (!self->bodies) return;
    for (int i = 0; i < self->bodies->count; ++i) {
        Body* body = self->bodies->data[i];
        int type = static_cast<unsigned char>(body->motion[8]);
        if (type == Keyframed || type == Fixed) continue;
        Velocity value;
        CopyPosition(input, value);
        ActivateBody(body);
        reinterpret_cast<ForceMotion*>(body->motion)->ApplyAngularImpulse(value);
    }
}

void ApplyForceToBodies(PhysicsRigidBody* self, float dt, const Velocity& input) {
    if (!self->bodies) return;
    for (int i = 0; i < self->bodies->count; ++i) {
        Body* body = self->bodies->data[i];
        int type = static_cast<unsigned char>(body->motion[8]);
        if (type == Keyframed || type == Fixed) continue;
        Velocity value;
        CopyPosition(input, value);
        ActivateBody(body);
        reinterpret_cast<ForceMotion*>(body->motion)->ApplyForce(dt, value);
    }
}

void ApplyForceAtPointToBodies(PhysicsRigidBody* self, float dt, const Velocity& input, const Velocity& point) {
    if (!self->bodies) return;
    for (int i = 0; i < self->bodies->count; ++i) {
        Body* body = self->bodies->data[i];
        int type = static_cast<unsigned char>(body->motion[8]);
        if (type == Keyframed || type == Fixed) continue;
        Velocity value, position;
        CopyPosition(input, value);
        CopyPosition(point, position);
        ActivateBody(body);
        reinterpret_cast<ForceMotion*>(body->motion)->ApplyForceAtPoint(dt, value, position);
    }
}

void ApplyTorqueToBodies(PhysicsRigidBody* self, float dt, const Velocity& input) {
    if (!self->bodies) return;
    for (int i = 0; i < self->bodies->count; ++i) {
        Body* body = self->bodies->data[i];
        int type = static_cast<unsigned char>(body->motion[8]);
        if (type == Keyframed || type == Fixed) continue;
        Velocity value;
        CopyPosition(input, value);
        ActivateBody(body);
        reinterpret_cast<ForceMotion*>(body->motion)->ApplyTorque(dt, value);
    }
}

#endif

#ifdef RANGE_RigidPaintCenter
void HandlePaintThinnerStimAtCenter(PhysicsRigidBody* self, bool paint, float amount,
                                    const Velocity&, const Velocity& direction,
                                    const Handle& source, const Handle& target) {
    Velocity center;
    GetCenter(self->owner, center);
    self->HandlePaintThinnerStim(paint, amount, center, direction, source, target);
}
#endif

#ifdef RANGE_RigidAdd
void AddHavokSystemToWorld(PhysicsRigidBody* self, PhysicsWorld* world) {
    if (world && self->bodies && !self->inWorld) {
        AddPhysicsSystem(world, self->bodies);
        self->inWorld = true;
    }
}
#endif

#ifdef RANGE_RigidRemove
void RemoveHavokSystemFromWorld(PhysicsRigidBody* self, PhysicsWorld* world) {
    if (world && self->bodies && self->inWorld) {
        RemovePhysicsSystem(world, self->bodies);
        self->inWorld = false;
    }
}
#endif

#ifdef RANGE_RigidState
PropertyByte ReadBodyFlag(PhysicsRigidBody* self) {
    PropertyByte result = 0;
    reinterpret_cast<ComponentProperties*>(self->component)->ReadBool(&rigidProperties[9]->fields[0], &result, 0);
    return result;
}

__declspec(noinline) void UpdateRigidBody(PhysicsRigidBody* self, float) {
    RefreshPhysics(self->bodies, self->owner, self->pending);
    self->pending = false;
}

void DisableRigidBody(PhysicsRigidBody* self, bool disabled) {
    self->disabled = disabled;
    UpdateRigidBody(self, zero);
}
#endif

#ifdef RANGE_RigidLayers
bool SetCollisionLayer(PhysicsRigidBody* self, int layer) {
    if (self->layerOverride) {
        self->savedLayer = layer;
        return true;
    }
    bool changed = ChangeLayer(self, layer) != -1;
    if (changed) self->savedLayer = layer;
    return changed;
}

bool OverrideCollisionLayer(PhysicsRigidBody* self, int layer) {
    int old = ChangeLayer(self, layer);
    if (old == -1) return false;
    if (!self->layerOverride) {
        self->savedLayer = old;
        self->layerOverride = true;
    }
    return true;
}

bool RestoreCollisionLayer(PhysicsRigidBody* self) {
    if (self->layerOverride) {
        self->layerOverride = false;
        return ChangeLayer(self, self->savedLayer) != -1;
    }
    return false;
}
#endif


struct CollisionBody {
    char unknown00[8];
    PhysicsWorld* world;
    char unknown0C[0x20];
    unsigned filter;
};
void UpdateFilter(PhysicsWorld*, CollisionBody*, int, int);
const PropertyByte& GetPainted(PhysicsRigidBody*);
const PropertyByte& GetReal(PhysicsRigidBody*);
void* GetSceneRoot(EntityView*, bool);
void* GetRenderNode(EntityView*);
const PropertyByte& GetUseParentScene(PhysicsRigidBody*);
int& ReadLayer(void*);
void StoreLayer(void*, const int&);
void StoreName(void*, const Name&);

inline unsigned FilterInfo(unsigned layer, unsigned group, unsigned subsystem,
                           unsigned excluded, unsigned real, unsigned painted) {
    // A painted body always participates in the real collision group.
    if (painted) real = 1;
    return (layer | (group << 17)) |
           (((excluded << 10) | (subsystem << 5)) | ((painted << 16) | (real << 15)));
}

#ifdef RANGE_RigidFilter
unsigned SetCollisionFilter(PhysicsRigidBody* self, unsigned layer, unsigned group,
                            unsigned subsystem, unsigned excluded, unsigned real, unsigned painted) {
    if (self->bodies) {
        unsigned filter = FilterInfo(layer, group, subsystem, excluded, real, painted);
        for (int i = 0; i < self->bodies->count; ++i) {
            CollisionBody* body = reinterpret_cast<CollisionBody*>(self->bodies->data[i]);
            if (filter != body->filter) {
                body->filter = filter;
                if (body->world) UpdateFilter(body->world, body, 0, 1);
            }
        }
        return filter;
    }
    return 0;
}
#endif

unsigned SetCollisionFilter(PhysicsRigidBody*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);

#ifdef RANGE_RigidSystemInfo
unsigned SetCollisionFilterSystemInfo(PhysicsRigidBody* self, unsigned group, unsigned subsystem,
                                      unsigned excluded) {
    int layer = 0;
    reinterpret_cast<ComponentProperties*>(self->component)->ReadInt(&rigidProperties[1]->fields[0], &layer, 0);
    int selected = layer;
    return SetCollisionFilter(self, selected, group, subsystem, excluded, GetReal(self), GetPainted(self));
}
#endif


#ifdef RANGE_RigidScene
bool IsUnpainted(PhysicsRigidBody* self) {
    return !GetPainted(self);
}

void* GetSceneRootForEffects(PhysicsRigidBody* self, EntityView* entity) {
    if (GetUseParentScene(self)) return GetSceneRoot(entity, true);
    return GetRenderNode(entity);
}
#endif

#ifdef RANGE_RigidLayerProperty
void SetLayerProperty(PhysicsRigidBody* self, void* property, const int& value) {
    int previous = ReadLayer(property);
    StoreLayer(property, value);
    if (!self->locked && previous != value) self->RefreshLayer();
}
#endif

#ifdef RANGE_RigidName
void SetHkxFilePath(PhysicsRigidBody* self, void* property, const Name& value) {
    StoreName(property, value);
    if (!self->locked) self->dirty = true;
}
#endif


#ifdef RANGE_RigidDirty
void MarkPhysicsDirty(PhysicsRigidBody* self) {
    self->dirty = true;
    self->RefreshPhysicsState();
}
#endif
}
