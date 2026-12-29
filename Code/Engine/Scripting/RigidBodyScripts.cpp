#include "Entities/ActorView.h"
#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct PhysicsContext {
    void* unknown;
    void* simulation;
};
struct PhysicsWorldView : World {
    char unknown6C[0x2C];
    PhysicsContext* physics;
};
struct BodyView : Unresolved<0x2F4, 0x35C, Disableable> {
    virtual void AddToWorld(void*) = 0;
    virtual void RemoveFromWorld(void*) = 0;
};
struct CharacterBodyView {
    char unknown[0x7B];
    bool wantsCollisionEvents;
};
BodyView* GetRigidBody(EntityView*);
CharacterBodyView* GetCharacterBody(EntityView*);
extern const int ignoreCollision;
void SetCollisionFilter(EntityView*, EntityView*, int);

#ifdef RANGE_Script_SetCharacterWantsCollisionEventsSet
int Script_SetCharacterWantsCollisionEventsSet(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "CharacterRigidBody_SetWantsCollisionEventsSet", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool enabled;
    PopBool(&args, enabled);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        CharacterBodyView* body = GetCharacterBody(entity);
        if (body) body->wantsCollisionEvents = enabled;
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetEntitiesToNotCollide
int Script_SetEntitiesToNotCollide(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "CharacterRigidBody_SetEntitiesToNotCollide", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner, other;
    PopHandle(&args, other);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    EntityView* target = ResolveEntity(other);
    SetCollisionFilter(entity, target, ignoreCollision);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_RemovePhysicsFromWorld
int Script_RemovePhysicsFromWorld(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "RigidBody_RemovePhysicsFromWorld", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        BodyView* body = GetRigidBody(entity);
        if (body) body->RemoveFromWorld(static_cast<PhysicsWorldView*>(world)->physics->simulation);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AddPhysicsToWorld
int Script_AddPhysicsToWorld(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "RigidBody_AddPhysicsToWorld", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (entity) {
        BodyView* body = GetRigidBody(entity);
        if (body) body->AddToWorld(static_cast<PhysicsWorldView*>(world)->physics->simulation);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
