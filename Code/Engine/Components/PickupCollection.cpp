#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptContext.h"

extern "C" {
#ifdef RANGE_CompletePickup
struct PickupOwner : ComponentProperties {};
void Pickup_ClearTarget(PickupOwner*);
void RemoveByHandle(World*, const Handle&);
inline void SetInstigator(ScriptEvent& event, JPSGeneralEntity* entity) {
    Handle owner = HandleFor(entity);
    event.instigator = owner.id;
}
void CompletePickup(PickupOwner* self) {
    ScriptEvent event;
    event.dispatch = eventTable;
    event.type = 0xB1;
    event.instigator = 0;
    event.activator = 0;
    SetInstigator(event, self->owner);
    event.type = 0x25;
    SendEvent(directory, &event, 0);
    Pickup_ClearTarget(self);
    Handle target = HandleFor(self->owner);
    RemoveByHandle(world, target);
}
#endif
}
