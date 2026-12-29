#pragma once
#include "BehaviorContext.h"

namespace AI {
struct Weapon;
struct Attack {
    virtual void GetFactory() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Shutdown() = 0;
    virtual bool CanRun(Context*) = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual void GetName() = 0;
    virtual void Unknown34() = 0;
    virtual void Unknown38() = 0;
    virtual void Configure(void*) = 0;
    virtual void Destroy(int) = 0;
    virtual int Requirement(BrainOwner*) = 0;
    virtual void UpdateBackground() = 0;
    virtual void Unknown4C() = 0;
    virtual void Exit() = 0;
    virtual int Update() = 0;
    virtual void OnTaskFinished() = 0;
    virtual bool OnEvent() = 0;
    virtual bool OnAnyEvent() = 0;
    virtual bool IsTargetValid(Context, Handle) = 0;
    virtual Handle Target(Context*) = 0;
    virtual void Unknown6C() = 0;
    virtual bool CanAttack(Context*, EntityView*) = 0;
    virtual void Unknown74() = 0;
    virtual bool CheckTarget(Context*, EntityView*) = 0;
    virtual bool CheckPlayerPermission() = 0;
    virtual bool RequiresPermission() = 0;
    virtual void PermissionDenied(int) = 0;
    virtual Handle SelectWeapon(Context*, Handle) = 0;
    char unknown04[0x34];
    int state;
    Handle target, weapon;
    unsigned category;
    bool firing;
    float fallback;
    unsigned unknown50, unknown54;
    bool enabled;
    char unknown59[7];
    Handle previous;
};
}

extern "C" {
AI::Weapon* CurrentWeapon(AI::Attack*);
void StopFiringWeapon(AI::Weapon*);
void EndAttack(AI::Attack*, AI::Context*);
Handle ChooseAttackWeapon(AI::Attack*, AI::Context*, const Handle&);
}
