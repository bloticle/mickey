#include "AttackBehavior.h"
#include "Components/ShooterComponent.h"

using namespace AI;

namespace {
struct Event {
    unsigned short type;
    char unknown02[0xe];
    int index;
};
struct Notification { BrainOwner* brain; Event* event; };
struct Charge : Attack {
    char unknown64[0x68];
    bool overrideActive;
    unsigned previousMode;
    bool charging, hit;
};
struct Motion;
struct Vulnerability;
struct Movement {
    virtual void Unknown08() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown1C() = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual void Unknown30() = 0;
    virtual void Unknown34() = 0;
    virtual void Unknown38() = 0;
    virtual void Unknown3C() = 0;
    virtual void Stop() = 0;
};
}

extern "C" {
Weapon* ResolveWeapon(const Handle&);
bool CanFireAt(Weapon*, EntityView*);
Vulnerability* GetVulnerability(EntityView*);
void RestoreMode(Vulnerability*, unsigned);
void RemoveOverride(Vulnerability*, const Name&);
void RestoreBlast(Charge*, Context*);
Movement* GetMovement(EntityView*);
Motion* GetMotion(EntityView*);
void SetChargeMotion(Motion*, bool);
void HandleAttackEvent(Attack*, Notification*);
Shooter* GetShooterToUse(Weapon*);
int GetShotsLeft(Weapon*);
bool PrepareProjectiles(Shooter*);
bool PrepareSingleScriptedProjectile(Shooter*, unsigned);
void PrepareShot(Attack*, BrainOwner*, unsigned);
void PrepareVolley(Attack*, BrainOwner*);

#ifdef RANGE_SelectChargeWeapon
Handle SelectChargeWeapon(Charge* self, Context* context, const Handle& target) {
    Handle selected = ChooseAttackWeapon(self, context, Handle(target));
    Weapon* weapon = ResolveWeapon(selected);
    EntityView* entity = ResolveEntity(target);
    if (!weapon || !CanFireAt(weapon, entity)) return Handle();
    return selected;
}
#endif

#ifdef RANGE_RestoreBlast
void RestoreBlast(Charge* self, Context* context) {
    if (self->overrideActive) {
        self->overrideActive = false;
        Vulnerability* vulnerability = GetVulnerability(context->brain->actor);
        RestoreMode(vulnerability, self->previousMode);
        Name blast = {Intern("Blast")};
        RemoveOverride(vulnerability, blast);
        ReleaseName(&blast);
    }
}
#endif

#ifdef RANGE_EndCharge
void EndCharge(Charge* self, Context* context) {
    EndAttack(self, context);
    RestoreBlast(self, context);
    GetMovement(context->brain->actor)->Stop();
    Motion* motion = GetMotion(context->brain->actor);
    if (motion) SetChargeMotion(motion, false);
    Weapon* weapon = ResolveWeapon(self->weapon);
    if (weapon) StopFiringWeapon(weapon);
    self->firing = false;
    self->charging = false;
    self->hit = false;
}
#endif

#ifdef RANGE_HandleRangedEvent
bool HandleRangedEvent(Attack* self, Notification* message) {
    HandleAttackEvent(self, message);
    Event* event = message->event;
    if (event->type == 9) {
        if (event->index == 152) PrepareVolley(self, message->brain);
    } else if (event->type == 149) {
        PrepareShot(self, message->brain, event->index);
    }
    return false;
}
#endif

inline void AimShooter(Attack* self, Shooter* shooter) {
    EntityView* target = ResolveEntity(self->target);
    shooter->WriteEntity(&shooterProperties.target->fields[0], target, 0);
}

#ifdef RANGE_PrepareShot
void PrepareShot(Attack* self, BrainOwner*, unsigned index) {
    Shooter* shooter = 0;
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) shooter = GetShooterToUse(weapon);
    if (shooter && GetShotsLeft(weapon)) {
        AimShooter(self, shooter);
        PrepareSingleScriptedProjectile(shooter, index);
    }
}
#endif

#ifdef RANGE_PrepareVolley
void PrepareVolley(Attack* self, BrainOwner*) {
    Shooter* shooter = 0;
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) shooter = GetShooterToUse(weapon);
    if (shooter && GetShotsLeft(weapon)) {
        AimShooter(self, shooter);
        PrepareProjectiles(shooter);
    }
}
#endif
}
