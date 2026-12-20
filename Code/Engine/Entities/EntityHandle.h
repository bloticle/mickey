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

struct World {
    char unknown[0x68];
    Handle player;
};

extern "C" {
extern World* world;
}
