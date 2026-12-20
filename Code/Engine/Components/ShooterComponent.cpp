#include "Components/ShooterComponent.h"
#include "Scripting/ScriptArgs.h"

struct ProjectileVector {
    __vec2x32float__ xy, zw;
} __attribute__((aligned(16)));

struct SpawnQuery {
    int group, index;
    unsigned flags;
    char unknown0C[0x14];
    unsigned unknown20;
    char unknown24[0x3C];
} __attribute__((aligned(16)));

struct SpawnSelector {
    virtual unsigned Count(const SpawnQuery&) = 0;
};

extern "C" {
extern int expectedArgs;
void PopVector(ScriptArgs*, ProjectileVector&);
void Velocity(EntityView*, ProjectileVector*);
void DropBombs(Shooter*, const ProjectileVector&);
void SetTargetPoint(Shooter*, const ProjectileVector&);
void ClearTargetPoint(Shooter*);
bool PrepareProjectiles(Shooter*);
void RemoveProjectiles(Shooter*);
bool LaunchProjectile(Shooter*, EntityView*, int);
void RemoveEntity(World*, EntityView**);

#ifdef DRAFT_ShooterTargetPoint
void SetTargetPoint(Shooter* self, const ProjectileVector& point) {
    const Name* target = &shooterProperties.target->fields[0];
    self->WriteEntity(target, 0, 0);
    self->targetXY = point.xy;
    self->targetZW = point.zw;
    self->hasTargetPoint = true;
}
#endif

#ifdef RANGE_ShooterTarget
void ClearTargetPoint(Shooter* self) {
    self->hasTargetPoint = false;
}
#endif

EntityView* CreateAndPrepareProjectile(Shooter*, unsigned);
void InsertProjectile(ProjectileList*, unsigned short, const Handle&);

#ifdef RANGE_ShooterPrepare
bool PrepareProjectiles(Shooter* self) {
    if (self->projectiles.count) return false;
    unsigned count = 0;
    if (!static_cast<unsigned char>(self->GetElementCount(
            &shooterProperties.projectileSpawnIndex->fields[0], &count)))
        return false;
    if (self->selector) {
        SpawnQuery query;
        query.group = -1;
        query.index = -1;
        query.flags = 0;
        query.unknown20 = 0;
        count = self->selector->Count(query);
    }
    bool success = true;
    for (unsigned i = 0; i < count; ++i) {
        EntityView* entity = CreateAndPrepareProjectile(self, i);
        if (!entity) {
            success = false;
            continue;
        }
        InsertProjectile(&self->projectiles, self->projectiles.count, HandleFor(entity));
    }
    return success;
}
#endif

#ifdef RANGE_ShooterPrepareSingle
bool PrepareSingleScriptedProjectile(Shooter* self, unsigned index) {
    if (self->projectiles.count) return false;
    unsigned count = 0;
    if (!static_cast<unsigned char>(self->GetElementCount(
            &shooterProperties.projectileSpawnIndex->fields[0], &count)))
        return false;
    // Retail allows the boundary index through to projectile creation.
    if (index > count) return false;
    EntityView* entity = CreateAndPrepareProjectile(self, index);
    if (!entity) return false;
    InsertProjectile(&self->projectiles, self->projectiles.count, HandleFor(entity));
    return true;
}
#endif

#ifdef RANGE_ShooterLaunch
bool LaunchProjectiles(Shooter* self) {
    if (!self->projectiles.count) return false;
    bool success = true;
    for (int i = 0; i < self->projectiles.count; ++i) {
        Handle& handle = self->projectiles.At(i);
        World* registry = world;
        EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
        if (!entity) {
            success = false;
            continue;
        }
        if (!LaunchProjectile(self, entity, i)) success = false;
    }
    self->projectiles.count = 0;
    return success;
}
#endif

#ifdef RANGE_ShooterRemove
void RemoveProjectiles(Shooter* self) {
    for (int i = 0; i < self->projectiles.count; ++i) {
        Handle& handle = self->projectiles.At(i);
        World* registry = world;
        EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
        if (!entity) continue;
        EntityView* held = entity;
        if (held) held->AddReference();
        RemoveEntity(world, &held);
        if (held) held->RemoveReference();
    }
    self->projectiles.count = 0;
}

ProjectileList* GetProjectiles(Shooter* self) {
    return &self->projectiles;
}
#endif

inline int Done(ScriptArgs& args) {
    ReleaseArgs(&args, -1);
    return 0;
}

#ifdef RANGE_Script_Shooter_DropBombs
int Script_Shooter_DropBombs(ScriptState* state) {
    ScriptArgs args = {state};
    unsigned supplied = Count(&args);
    if (supplied < 1) {
        Message message;
        InitMessage(&message, message.text, sizeof(message.text),
                    "Too few arguments passed to %s - got %d, needed %d");
        Message& named = AddName(message, "Shooter_DropBombs");
        Message& actual = AddUnsigned(named, supplied);
        Message& complete = AddNumber(actual, expectedArgs);
        ScriptError(&args, GetMessage(&complete));
        ReleaseMessage(&message, 0);
    }
    Handle owner;
    ProjectileVector velocity;
    int count = Count(&args);
    if (count > 1) PopVector(&args, velocity);
    if (count > 0) PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Shooter* shooter = GetShooter(entity);
    if (!shooter) return Done(args);
    if (supplied == 1) Velocity(entity, &velocity);
    DropBombs(shooter, velocity);
    return Done(args);
}
#endif

#ifdef RANGE_Script_Shooter_PrepareProjectiles
int Script_Shooter_PrepareProjectiles(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Shooter_PrepareProjectiles", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Shooter* shooter = GetShooter(entity);
    if (!shooter) return Done(args);
    PrepareProjectiles(shooter);
    return Done(args);
}
#endif

#ifdef RANGE_Script_Shooter_LaunchProjectiles
int Script_Shooter_LaunchProjectiles(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Shooter_LaunchProjectiles", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Shooter* shooter = GetShooter(entity);
    if (!shooter) return Done(args);
    LaunchProjectiles(shooter);
    return Done(args);
}
#endif

#ifdef RANGE_Script_Shooter_RemoveProjectiles
int Script_Shooter_RemoveProjectiles(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Shooter_RemoveProjectiles", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Shooter* shooter = GetShooter(entity);
    if (!shooter) return Done(args);
    RemoveProjectiles(shooter);
    return Done(args);
}
#endif

#ifdef RANGE_Script_Shooter_SetTargetPoint
int Script_Shooter_SetTargetPoint(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Shooter_SetTargetPoint", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    ProjectileVector point;
    PopVector(&args, point);
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Shooter* shooter = GetShooter(entity);
    if (!shooter) return Done(args);
    SetTargetPoint(shooter, point);
    return Done(args);
}
#endif

#ifdef RANGE_Script_Shooter_ClearTargetPoint
int Script_Shooter_ClearTargetPoint(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Shooter_ClearTargetPoint", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    World* registry = world;
    EntityView* entity = owner.id == 0 ? 0 : Resolve(registry, owner);
    if (!entity) return Done(args);
    Shooter* shooter = GetShooter(entity);
    if (!shooter) return Done(args);
    ClearTargetPoint(shooter);
    return Done(args);
}
#endif
}
