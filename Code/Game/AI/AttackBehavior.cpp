#include "AttackBehavior.h"

using namespace AI;

namespace {
struct Arsenal;
struct Controller;
struct Permissions;
struct WeaponChoice {
    void* type;
    Arsenal* arsenal;
    unsigned flags;
    const Handle* target;
};
struct AttackStorage {
    void* type;
    char unknown04[0x34];
    int state;
    unsigned target, weapon, category;
    bool firing;
    float fallback;
    unsigned unknown50, unknown54;
    bool enabled;
};
}

extern "C" {
extern const float zero, invalid;
extern Permissions* permissions;
extern char choiceType[], attackType[];
void InitTaskGroup(void*);
bool CheckBase(Attack*, Context*, EntityView*);
bool IsControllable(EntityView*);
bool IsAlly(EntityView*, EntityView*);
bool HasMovement(EntityView*);
bool RequestPermission(Permissions*, Actor*, int&);
void SetAttacking(Permissions*, Actor*, bool);
Controller* FindController(EntityView*);
int GetControllerState(Controller*);
bool AllowState(int);
Arsenal* GetArsenal(EntityView*);
Handle SelectWeapon(Arsenal*, const WeaponChoice&);
Handle ChooseBestWeapon(Arsenal*, unsigned, const Handle&);
void SetWeapon(Arsenal*, const Handle&);
Weapon* GetWeapon(EntityView*);
float WeaponRange(Weapon*);
void Listen(Attack*, BrainOwner*, int, int);
void ReleasePermission(Attack*, Context*);

#ifdef RANGE_CheckAttraction
bool CheckAttraction(Attack*, Context* context) {
    Controller* controller = FindController(ResolveEntity(context->brain->attraction));
    if (controller) return AllowState(GetControllerState(controller));
    return true;
}
#endif

#ifdef RANGE_CheckAttackTarget
bool CheckAttackTarget(Attack* self, Context* context, EntityView* entity) {
    if (!CheckBase(self, context, entity)) return false;
    bool valid = self->CheckTarget(context, entity);
    return valid;
}
#endif

#ifdef RANGE_SelectAttackWeapon
Handle SelectAttackWeapon(Attack*, Context* context, const Handle& target) {
    Arsenal* arsenal = GetArsenal(context->brain->actor);
    WeaponChoice choice;
    choice.type = choiceType;
    choice.arsenal = arsenal;
    choice.flags = 0;
    choice.target = &target;
    return SelectWeapon(arsenal, choice);
}
#endif

#ifdef RANGE_InitAttack
AttackStorage* InitAttack(AttackStorage* self, unsigned category) {
    InitTaskGroup(self);
    self->type = attackType;
    self->state = 0;
    self->target = 0;
    self->weapon = 0;
    self->category = category;
    self->firing = false;
    self->fallback = zero;
    self->unknown50 = 0;
    self->unknown54 = 0;
    self->enabled = true;
    return self;
}
#endif

#ifdef RANGE_CanStartAttack
bool CanStartAttack(Attack* self, Context* context) {
    Handle target = self->Target(context);
    EntityView* entity = ResolveEntity(target);
    if (!entity) return false;
    if (!self->IsTargetValid(*context, target)) return false;
    Handle weapon = self->SelectWeapon(context, target);
    if (!weapon.id) return false;
    bool valid = self->CanAttack(context, entity);
    return valid;
}
#endif

#ifdef RANGE_CheckHostility
bool CheckHostility(Attack*, Context* context, EntityView* entity) {
    if (!IsControllable(entity)) return true;
    if (IsAlly(context->brain->actor, entity)) return false;
    return true;
}
#endif

#ifdef RANGE_CheckPermission
bool CheckPermission(Attack* self, Context* context, EntityView* target) {
    int reason;
    if (self->CheckPlayerPermission()) {
        Handle player = world->player;
        if (target == ResolveEntity(player)) {
            reason = 0;
            if (!HasMovement(context->brain->actor)) return true;
            if (!RequestPermission(permissions, context->brain->actor, reason)) {
                self->PermissionDenied(reason);
                return false;
            }
        }
    }
    return true;
}
#endif

#ifdef RANGE_ChooseAttackWeapon
Handle ChooseAttackWeapon(Attack* self, Context* context, const Handle& target) {
    Arsenal* arsenal = GetArsenal(context->brain->actor);
    if (!arsenal) return Handle();
    return ChooseBestWeapon(arsenal, self->category, target);
}
#endif

#ifdef RANGE_BeginAttack
void BeginAttack(Attack* self, Context* context) {
    self->target = self->Target(context);
    self->weapon = self->SelectWeapon(context, self->target);
    self->firing = false;
    SetWeapon(GetArsenal(context->brain->actor), self->weapon);
    Listen(self, context->brain, 9, 0);
    if (self->RequiresPermission() && self->target.id == world->player.id)
        SetAttacking(permissions, context->brain->actor, true);
}
#endif

#ifdef RANGE_ReleasePermission
void ReleasePermission(Attack* self, Context* context) {
    if (self->RequiresPermission())
        SetAttacking(permissions, context->brain->actor, false);
}
#endif

#ifdef RANGE_EndAttack
void EndAttack(Attack* self, Context* context) {
    self->firing = false;
    EntityView* entity = ResolveEntity(self->weapon);
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) StopFiringWeapon(weapon);
    }
    self->weapon.id = 0;
    Arsenal* arsenal = GetArsenal(context->brain->actor);
    if (arsenal) SetWeapon(arsenal, self->weapon);
    ReleasePermission(self, context);
}
#endif

#ifdef RANGE_GetAttackRange
float GetAttackRange(Attack* self) {
    float range = invalid;
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) range = WeaponRange(weapon);
    if (range < zero) return self->fallback;
    return range;
}
#endif

#ifdef RANGE_CurrentWeapon
Weapon* CurrentWeapon(Attack* self) {
    EntityView* entity = ResolveEntity(self->weapon);
    if (entity) {
        Weapon* weapon = GetWeapon(entity);
        if (weapon) return weapon;
    }
    return 0;
}
#endif
}
