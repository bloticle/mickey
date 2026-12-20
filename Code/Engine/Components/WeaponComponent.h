#pragma once
#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

struct Weapon : ComponentProperties {
    char unknown2C[5];
    bool hit;
    char unknown32[2];
    Handle hitEntity;
    float refireTimer;
};

extern "C" {
Weapon* GetWeapon(EntityView*);
int GetShotsLeft(Weapon*);
void SetAttackAnimation(Weapon*);
int GetTypeFromString(const Name&);
}
