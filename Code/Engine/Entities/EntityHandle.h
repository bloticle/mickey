#pragma once

// The Wii engine uses zero for an empty entity reference. Nontrivial copies
// also determine how the compiler passes a handle and returns it by value.
struct Handle {
    unsigned id;
    enum Output { ForWrite };
    explicit Handle(Output) {}
    Handle() : id(0) {}
    Handle(const Handle& other) : id(other.id) {}
};

#include "Containers/HashTable.h"
// Entity interfaces follow the eight-byte reference-counted base on Wii.
struct EntityView {
    virtual void AddReference() = 0;
    virtual void RemoveReference() = 0;
};
typedef HashTable<unsigned, EntityView*> EntityMap;
typedef HashTable<EntityView*, unsigned> HandleMap;
struct World {
    EntityMap entities;
    HandleMap handles;
    char unknown[0x28];
    Handle player;
};

extern "C" {
extern World* world;
}
