#pragma once
#include "Components/ComponentProperties.h"

// Construction installs the common value table before a property-specific
// factory replaces it. The intermediate table has no registered descriptor.
template<class T> struct ValueStorage {
    const void* dispatch;
    T data;
};
