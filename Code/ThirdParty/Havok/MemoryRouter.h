#pragma once

// Wii layout shared by array growth and stack allocation.
struct HkAllocator {
    virtual ~HkAllocator();
    virtual void* blockAlloc(int size);
    virtual void blockFree(void* p, int size);
};

struct HkMemoryRouter {
    char* lifoCur;
    char pad[0x0C];
    HkAllocator* heap;
    HkAllocator* temp;
    HkAllocator* debug;
    HkAllocator* solver;
};

extern "C" {
HkMemoryRouter* HkGetMemory();
}

#ifndef ARR_ROUTER
#define ARR_ROUTER heap
#endif
