#pragma once
#include "Components/ComponentProperties.h"
#include "Entities/EntityLookup.h"

struct ShooterProperties {
    PropertyDescriptor* target;
    PropertyDescriptor* speed;
    PropertyDescriptor* unknown08[2];
    PropertyDescriptor* deliveryMethod;
    PropertyDescriptor* unknown14[5];
    PropertyDescriptor* projectileSpawnIndex;
};

struct ProjectileList {
    Handle* data;
    unsigned short count, capacity;
    Handle& At(unsigned short index) { return data[index]; }
};
struct SpawnSelector;
struct Shooter : ComponentProperties {
    char unknown2C[4];
    SpawnSelector* selector;
    char unknown34[8];
    ProjectileList projectiles;
    char unknown44[0x1C];
    bool hasTargetPoint;
    char unknown61[0x0F];
    __vec2x32float__ targetXY, targetZW;
};

extern "C" {
extern ShooterProperties shooterProperties;
Shooter* GetShooter(EntityView*);
bool LaunchProjectiles(Shooter*);
}
