#pragma once

// The high two bits of the capacity word are Havok array flags.
struct AnimationTable {
    const char** data;
    int size;
    unsigned capacity;
    char map[16];
};
