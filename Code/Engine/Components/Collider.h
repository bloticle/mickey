#pragma once
#include "Components/ComponentProperties.h"

struct Body;
struct BodyList {
    char unknown00[8];
    Body** data;
    int count;
};
struct Collider : Unresolved<0x310, 0x368, ComponentProperties> {
    virtual Body* GetBody(int) = 0;
    char unknown2C[0x30];
    BodyList* bodies;
};

typedef __vec2x32float__ Pair;
struct Velocity {
    union {
        struct { Pair xy, zw; };
        struct { float x, y, z, w; };
    };
} __attribute__((aligned(16)));

struct Motion : Unresolved<8, 0x48> {
    virtual void SetLinearVelocity(const Velocity&) = 0;
    virtual void SetAngularVelocity(const Velocity&) = 0;
};
struct Body {
    char unknown00[0xE0];
    char motion[0xD0];
    Velocity linear, angular;
};

extern "C" void ActivateBody(Body*);
