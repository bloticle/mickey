#pragma once
#include "Entities/EntityHandle.h"

extern "C" {
EntityView* Resolve(World*, const Handle&);
Handle MakeHandle(World*, EntityView*);
}

inline Handle HandleFor(EntityView* entity) {
    World* registry = world;
    if (!entity)
        return Handle();
    return MakeHandle(registry, entity);
}
