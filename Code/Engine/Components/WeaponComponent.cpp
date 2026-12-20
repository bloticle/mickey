#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptArgs.h"

struct Weapon : ComponentProperties {
    char unknown2C[5];
    bool hit;
    char unknown32[2];
    Handle hitEntity;
    float refireTimer;
};

struct WeaponProperties {
    PropertyDescriptor* damage;
    PropertyDescriptor* damageDirection;
    PropertyDescriptor* type;
    PropertyDescriptor* minRange;
    PropertyDescriptor* maxRange;
    PropertyDescriptor* minAngle;
    PropertyDescriptor* maxAngle;
    PropertyDescriptor* firingMethod;
    PropertyDescriptor* animationVariable;
    PropertyDescriptor* turnAroundTime;
    PropertyDescriptor* shots;
    PropertyDescriptor* minRefireTime;
    PropertyDescriptor* maxRefireTime;
    PropertyDescriptor* chargeType;
    PropertyDescriptor* chargeDistance;
    PropertyDescriptor* windupIdleTime;
};

struct WeaponHitEvent {
    unsigned short type;
    char unknown02[14];
    Handle target;
};

struct WeaponVector {
    __vec2x32float__ xy, zw;
} __attribute__((aligned(16)));
struct CastOptions {
    bool flags[5];
    unsigned ignored;
};
struct CastResult {
    char unknown[0x40];
} __attribute__((aligned(16)));

struct Node;
struct Skeleton;
extern "C" {
extern WeaponProperties properties;
extern PropertyDescriptor* shooterProperties[];
extern const float zero, randomMax;
extern int expectedArgs;
float JPSGeneralEntity_GetDeltaTime(JPSGeneralEntity*);
Weapon* GetWeapon(EntityView*);
ComponentProperties* GetShooter(EntityView*);
Node* GetNode(EntityView*);
JPSGeneralEntity** GetTarget(Node*);
Skeleton* GetSkeleton(EntityView*);
void SetInt(Skeleton*, int, int);
void* GetSecondaryMotion(EntityView*);
int RandomInt();
float GetDamage(Weapon*);
float GetMinRange(Weapon*);
float GetMaxRange(Weapon*);
float GetMinAngle(Weapon*);
float GetMaxAngle(Weapon*);
float GetTurnAroundTime(Weapon*);
float GetChargeDistance(Weapon*);
float GetWindupIdleTime(Weapon*);
void PushFloat(ScriptArgs*, float);
void EnableDamageVolume(Weapon*, bool);
void Shoot(ComponentProperties*);
void SetAttackAnimation(Weapon*);
ComponentProperties* GetShooterToUse(Weapon*);
int GetType(Weapon*);
int GetShotsLeft(Weapon*);
int AddShotsToWeapon(Weapon*, int);
void UpdateRefireTimer(Weapon*);
bool FireWeapon(Weapon*);
bool StopFiringWeapon(Weapon*);

#ifdef RANGE_UpdateWeaponComponent
void UpdateWeaponComponent(Weapon* self) {
    if (self->refireTimer > zero)
        self->refireTimer -= JPSGeneralEntity_GetDeltaTime(self->owner);
}
#endif

#ifdef RANGE_WeaponAttributes
int GetType(Weapon* self) {
    int value = 0;
    self->ReadInt(&properties.type->fields[0], &value, 0);
    return value;
}

float GetDamage(Weapon* self) {
    float value = zero;
    self->ReadFloat(&properties.damage->fields[0], &value, 0);
    return value;
}

int GetDamageDir(Weapon* self) {
    int value = 0;
    self->ReadInt(&properties.damageDirection->fields[0], &value, 0);
    return value;
}

float GetMinRange(Weapon* self) {
    float value = zero;
    self->ReadFloat(&properties.minRange->fields[0], &value, 0);
    return value;
}

float GetMaxRange(Weapon* self) {
    float value = zero;
    self->ReadFloat(&properties.maxRange->fields[0], &value, 0);
    return value;
}

float GetMinAngle(Weapon* self) {
    float value = zero;
    self->ReadFloat(&properties.minAngle->fields[0], &value, 0);
    return value;
}

float GetMaxAngle(Weapon* self) {
    float value = zero;
    self->ReadFloat(&properties.maxAngle->fields[0], &value, 0);
    return value;
}

float GetTurnAroundTime(Weapon* self) {
    float value = zero;
    self->ReadFloat(&properties.turnAroundTime->fields[0], &value, 0);
    return value;
}

#endif

#ifdef RANGE_WeaponCharge
int GetChargeType(Weapon* self) {
    int value = 3;
    if (GetType(self) == 2)
        self->ReadInt(&properties.chargeType->fields[0], &value, 0);
    return value;
}

float GetChargeDistance(Weapon* self) {
    float value = zero;
    self->ReadFloat(&properties.chargeDistance->fields[0], &value, 0);
    return value;
}

float GetWindupIdleTime(Weapon* self) {
    float value = zero;
    self->ReadFloat(&properties.windupIdleTime->fields[0], &value, 0);
    return value;
}

#endif

#ifdef RANGE_WeaponShots
int GetShotsLeft(Weapon* self) {
    int shots = -1;
    self->ReadInt(&properties.shots->fields[0], &shots, 0);
    return shots;
}

int AddShotsToWeapon(Weapon* self, int amount) {
    int shots = 0;
    self->ReadInt(&properties.shots->fields[0], &shots, 0);
    if (shots != -1) {
        shots += amount;
        if (shots < 0) shots = 0;
        self->WriteInt(&properties.shots->fields[0], shots, 0);
    }
    return shots;
}
#endif

#ifdef RANGE_WeaponAnimation
void SetAttackAnimation(Weapon* self) {
    Node* node = GetNode(self->owner);
    if (!node) return;
    Skeleton* skeleton = GetSkeleton(*GetTarget(node));
    if (!skeleton) return;
    int animation = 0;
    if (static_cast<unsigned char>(self->ReadInt(&properties.animationVariable->fields[0], &animation, 0)))
        SetInt(skeleton, 0x19, animation);
}

bool DidWeaponHit(Weapon* self) {
    return self->hit;
}
#endif

#ifdef RANGE_WeaponVacuum
void GetOwnerPose(const EntityView*, WeaponVector*);
int CastSegment(const WeaponVector&, const WeaponVector&, CastResult*, unsigned, bool, int, CastOptions*);

bool CanVacuumTarget(const EntityView* owner, const EntityView* target) {
    if (!owner || !target) return true;
    WeaponVector end, start;
    GetOwnerPose(target, &end);
    GetOwnerPose(owner, &start);
    CastOptions options;
    options.flags[0] = true;
    options.flags[1] = true;
    options.flags[2] = false;
    options.flags[3] = false;
    options.flags[4] = true;
    options.ignored = 0;
    CastResult result;
    return !CastSegment(start, end, &result, 0x600003, true, 0, &options);
}
#endif

#ifdef RANGE_WeaponChargeTarget
extern const float chargeTolerance;
void GetChargeDestination(WeaponVector*, Weapon*, EntityView*);
bool AdjustDestination(EntityView*, const WeaponVector&, WeaponVector*, float);
void GetPosition(EntityView*, WeaponVector*);
bool CanReach(const Handle&, const WeaponVector&, const WeaponVector&);

bool CanChargeTarget(Weapon* self, EntityView* target) {
    if (GetType(self) != 2) return false;
    Node* node = GetNode(self->owner);
    EntityView* actor;
    if (node) actor = *GetTarget(node);
    else actor = self->owner;
    WeaponVector destination;
    GetChargeDestination(&destination, self, target);
    WeaponVector adjusted;
    if (AdjustDestination(actor, destination, &adjusted, chargeTolerance))
        destination = adjusted;
    WeaponVector start;
    GetPosition(actor, &start);
    return CanReach(HandleFor(actor), start, destination);
}
#endif

// Retail .text 0x3DAC98. The paired loads and stores are still under review.
#ifdef DRAFT_WeaponChargeDestination
struct ChargeConstants {
    float zero, one, unknown08, epsilon;
};
extern const ChargeConstants chargeConstants;
int GetChargeType(Weapon*);
void PredictTarget(WeaponVector*, EntityView*, EntityView*);
void GetPosition(EntityView*, WeaponVector*);
float Length(const WeaponVector&);
void Scale(WeaponVector&, const float&);

void GetChargeDestination(WeaponVector* destination, Weapon* self, EntityView* target) {
    Node* node = GetNode(self->owner);
    EntityView* actor;
    if (node) actor = *GetTarget(node);
    else actor = self->owner;

    switch (GetChargeType(self)) {
    case 0:
    case 2: {
        WeaponVector predicted;
        PredictTarget(&predicted, actor, target);
        *destination = predicted;
        break;
    }
    case 1: {
        WeaponVector predicted;
        PredictTarget(&predicted, actor, target);
        *destination = predicted;
        WeaponVector start;
        GetPosition(self->owner, &start);
        destination->xy = destination->xy - start.xy;
        destination->zw = destination->zw - start.zw;
        float distance = Length(*destination);
        if (distance > chargeConstants.epsilon)
            Scale(*destination, chargeConstants.one / distance);
        __vec2x32float__ scale = (__vec2x32float__)(-GetChargeDistance(self));
        destination->xy = destination->xy * scale;
        destination->zw = destination->zw * scale;
        destination->xy = destination->xy + start.xy;
        destination->zw = destination->zw + start.zw;
        break;
    }
    }
}
#endif

#ifdef RANGE_WeaponShooter
float GetRefireTimeLeft(Weapon* self) {
    return self->refireTimer;
}

ComponentProperties* GetShooterToUse(Weapon* self) {
    ComponentProperties* shooter = GetShooter(self->owner);
    if (shooter) return shooter;
    Node* node = GetNode(self->owner);
    if (node) {
        JPSGeneralEntity* target = *GetTarget(node);
        if (target) shooter = GetShooter(target);
    }
    return shooter;
}
#endif

#ifdef RANGE_WeaponFire
bool FireWeapon(Weapon* self) {
    if (GetShotsLeft(self) == 0) return false;
    AddShotsToWeapon(self, -1);
    SetAttackAnimation(self);
    self->hit = false;
    self->hitEntity.id = 0;
    int method = 0;
    self->ReadInt(&properties.firingMethod->fields[0], &method, 0);
    switch (method) {
    case 0:
        if (GetType(self) == 1) {
            ComponentProperties* shooter = GetShooterToUse(self);
            if (shooter) {
                Shoot(shooter);
                shooter->WriteEntity(&shooterProperties[0]->fields[0], 0, 0);
            }
        }
        break;
    case 1:
        EnableDamageVolume(self, true);
        break;
    }
    return true;
}
#endif

#ifdef RANGE_WeaponRefire
void UpdateRefireTimer(Weapon* self) {
    float minimum = zero;
    self->ReadFloat(&properties.minRefireTime->fields[0], &minimum, 0);
    float maximum = zero;
    self->ReadFloat(&properties.maxRefireTime->fields[0], &maximum, 0);
    self->refireTimer = __fmadds((float)RandomInt() / randomMax, maximum - minimum, minimum);
}
#endif

#ifdef RANGE_WeaponStop
void ClearRefireTimer(Weapon* self) {
    self->refireTimer = zero;
}

bool StopFiringWeapon(Weapon* self) {
    int method = 0;
    self->ReadInt(&properties.firingMethod->fields[0], &method, 0);
    if (method == 1) EnableDamageVolume(self, false);
    UpdateRefireTimer(self);
    return true;
}

void HandleWeaponEvent(Weapon* self, WeaponHitEvent* event) {
    if (static_cast<int>(event->type) != 0x6B) return;
    World* registry = world;
    EntityView* target = event->target.id == 0 ? 0 : Resolve(registry, event->target);
    if (target && GetSecondaryMotion(target)) {
        self->hitEntity = event->target;
        self->hit = true;
    }
}
#endif

inline EntityView* PopOwner(ScriptArgs& args, Handle& owner) {
    PopHandle(&args, owner);
    World* registry = world;
    return owner.id == 0 ? 0 : Resolve(registry, owner);
}

#ifdef RANGE_Script_FireWeapon
int Script_FireWeapon(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_FireWeapon", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) FireWeapon(weapon);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_StopFiringWeapon
int Script_StopFiringWeapon(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_StopFiringWeapon", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) StopFiringWeapon(weapon);
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_GetTurnAroundTime
int Script_GetTurnAroundTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetTurnAroundTime", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    float result = zero;
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) result = GetTurnAroundTime(weapon);
    }
    PushFloat(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetShotsLeft
int Script_GetShotsLeft(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetShotsLeft", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    int result = -1;
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) result = GetShotsLeft(weapon);
    }
    PushInt(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_AddShotsToWeapon
int Script_AddShotsToWeapon(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_AddShotsToWeapon", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    int amount;
    PopInt(&args, amount);
    EntityView* entity = PopOwner(args, owner);
    int result = -1;
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) result = AddShotsToWeapon(weapon, amount);
    }
    PushInt(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetMinRange
int Script_GetMinRange(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetMinRange", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    float result = zero;
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) result = GetMinRange(weapon);
    }
    PushFloat(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetMaxRange
int Script_GetMaxRange(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetMaxRange", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    float result = zero;
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) result = GetMaxRange(weapon);
    }
    PushFloat(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetMinAngle
int Script_GetMinAngle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetMinAngle", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    float result = zero;
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) result = GetMinAngle(weapon);
    }
    PushFloat(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetMaxAngle
int Script_GetMaxAngle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetMaxAngle", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    float result = zero;
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) result = GetMaxAngle(weapon);
    }
    PushFloat(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif
}
