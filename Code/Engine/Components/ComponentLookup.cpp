#include "Components/ComponentLookup.h"

extern "C" {
// Retail inlines four recursive lookups before calling the fallback.
#pragma inline_depth(4)
inline EntityComponents* GetLookup(const ComponentLookup* lookup) {
    return lookup->source;
}

unsigned char FindTypeIndex(const EntityComponents* entity, unsigned char type) {
    if (entity->indices)
        return entity->indices[type];
    return FindTypeIndex(GetLookup(&entity->lookup), type);
}
}
