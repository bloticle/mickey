#pragma once
#include "Entities/EntityHandle.h"

struct EntityPrefix { char unknown[8]; };
template <class Base> struct ComponentOwner;
typedef ComponentOwner<EntityPrefix> EntityComponents;

struct ComponentLookup {
    EntityComponents* source;
};

extern "C" {
EntityComponents* GetLookup(const ComponentLookup*);
unsigned char FindTypeIndex(const EntityComponents*, unsigned char);
}

// The primary base occupies eight bytes, followed by the entity interface.
// The lookup source supplies the type map when this instance has no cache.
template <class Base>
struct ComponentOwner : Base, EntityView {
    char unknown0C[0xC];
    char** components;
    char unknown1C[12];
    ComponentLookup lookup;
    char unknown2C[0x18];
    unsigned char* indices;

    unsigned char Index(unsigned char type) const {
        return indices ? indices[type] : FindTypeIndex(GetLookup(&lookup), type);
    }

    template <int Offset>
    char* GetComponentByType(unsigned char type) const {
        unsigned char index = Index(type);
        if (index == 0xFF)
            return 0;
        char* component = components[index];
        if (component)
            component -= Offset;
        return component;
    }
};
