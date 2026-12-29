#pragma once
#include "Entities/EntityHandle.h"

extern "C" {
EntityView* Resolve(World*, const Handle&);
Handle MakeHandle(World*, EntityView*);
}

inline EntityView* ResolveEntity(const Handle& handle) {
    World* registry = world;
    return handle.id == 0 ? 0 : Resolve(registry, handle);
}

inline Handle HandleFor(EntityView* entity) {
    World* registry = world;
    if (!entity)
        return Handle();
    return MakeHandle(registry, entity);
}
