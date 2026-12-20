#include "Entities/EntityLookup.h"

extern "C" {
void FindEntity(EntityMap::Position*, EntityMap*, const unsigned&);
void FindHandle(HandleMap::Position*, HandleMap*, EntityView* const&);

EntityView* Resolve(World* registry, const Handle& handle) {
    EntityMap::Position found;
    unsigned id = handle.id;
    FindEntity(&found, &registry->entities, id);
    return !found.AtEnd(registry->entities) ? found.current->value : 0;
}

Handle MakeHandle(World* registry, EntityView* entity) {
    HandleMap::Position found;
    FindHandle(&found, &registry->handles, entity);
    Handle out(Handle::ForWrite);
    if (!found.AtEnd(registry->handles))
        out.id = found.current->value;
    else
        out.id = 0;
    return out;
}
}
