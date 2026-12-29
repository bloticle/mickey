#pragma once
#include "Entities/EntityLookup.h"

namespace AI {
struct RefCounted { virtual void AddRef() = 0; int refs; };
struct Actor : RefCounted, EntityView {};

struct BrainOwner {
    char unknown00[0x28];
    Actor* actor;
    char unknown2C[0x28];
    Handle target;
    bool reevaluate;
    char unknown59[0xB];
    Handle attraction;
    char unknown68[0x20];
    char stimuli[8];
    char unknown90[0xC];
    void* active;
};

struct Context {
    BrainOwner* brain;
    Context() {}
    Context(BrainOwner* owner) : brain(owner) {}
    Context(const Context& other) : brain(other.brain) {}
};
}
