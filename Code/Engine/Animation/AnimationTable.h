#pragma once
#include "Components/Dispatch.h"

struct Heap : Unresolved<8, 0x10> {
    virtual void FreeBlock(void*, int) = 0;
    virtual void* AllocateBuffer(int&, int) = 0;
    virtual void FreeBuffer(void*, int, int) = 0;
};
struct MemoryRouter {
    char unknown[16];
    Heap* heap;
};
extern "C" MemoryRouter* GetMemoryRouter();
extern "C" void ReserveArray(Heap*, void*, int, int);

// The high two bits of the capacity word are Havok array flags.
struct AnimationTable {
    const char** data;
    int size;
    unsigned capacity;
    char map[16];
};
