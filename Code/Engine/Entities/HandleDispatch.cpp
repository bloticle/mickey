// Resolve an entity handle through the global manager, then pass the result on.
// Thirty retail wrappers differ only in the function that receives the entity.
#include "Entities/EntityHandle.h"

struct HandleManager;

extern "C" {
extern HandleManager* entityHandleManager;
void* ResolveHandle(HandleManager* manager, const Handle* handle);
void* FromEntity(void* entity);

void* DispatchHandle(const Handle* handle)
{
    HandleManager* manager = entityHandleManager;
    return FromEntity(handle->id == 0 ? 0 : ResolveHandle(manager, handle));
}
}
