#pragma once
#include "ReferenceCount.h"
#include "Components/ComponentProperties.h"

struct CachedObject : ReferenceCounted { unsigned references; };
struct CachedSetting {
    CachedObject* object;
    char unknown04[12];
};

inline void ClearCached(CachedObject*& slot) {
    CachedObject* previous = slot;
    if (previous) {
        if (previous && !DecrementReference(previous->references))
            previous->DeleteThis();
        CachedObject* next = 0;
        slot = next;
        if (next)
            IncrementReference(next->references);
    }
}

inline void ReleaseSlot(CachedObject** slot) {
    if (slot) {
        CachedObject* object = *slot;
        if (object && !DecrementReference(object->references))
            object->DeleteThis();
    }
}

inline void ClearChannelGroup(CachedSetting* channels) {
    ClearCached(channels[0].object);
    ClearCached(channels[1].object);
    ClearCached(channels[2].object);
}
