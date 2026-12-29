#pragma once
#include "Entities/ActorView.h"

struct TeamView : Unresolved<0x2F4, 0x340, Disableable> {
    virtual void SetCurrentTeam(int, float) = 0;
    virtual int CurrentTeam() = 0;
    char unknown04[0x24];
    JPSGeneralEntity* owner;
    char unknown2C[0x14];
    bool temporary;
    float timeLeft;

    ComponentProperties* Properties() {
        return reinterpret_cast<ComponentProperties*>(reinterpret_cast<char*>(this) + 12);
    }
};

extern "C" TeamView* GetTeam(EntityView*);
