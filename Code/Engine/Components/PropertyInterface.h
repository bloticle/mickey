#pragma once
#include "Name.h"

// The secondary component interface starts eight bytes into ComponentHeader.
// Its own table is active only during construction of the base interface.
struct InterfaceStorage {
    const void* dispatch;
    unsigned id;
    Name name;
};

extern "C" InterfaceStorage* InitSecondary(InterfaceStorage*);
