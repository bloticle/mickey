#define RANGE_PlayerPickupTarget
#include <cassert>
#include "../Code/Engine/Components/PlayerPickupComponent.cpp"

struct Entity { unsigned id; };
struct World { Entity entities[3]; };
static PickupTargetView pickup;
static World storage = {{{0}, {1}, {2}}};
extern "C" {
World* world = &storage;
Entity* Resolve(World* w, const Handle& h) {
    return h.id > 0 && h.id < 3 ? &w->entities[h.id] : 0;
}
Entity* GetOwner(void* p) { return static_cast<Entity*>(p); }
PickupTargetView* GetPickup(Entity*) { return &pickup; }
Entity* GetEntity(void* p) { return static_cast<Entity*>(p); }
int IsValid(Entity* e) { return e && e->id; }
Handle MakeHandle(World*, Entity* e) {
    Handle h;
    h.id = e->id;
    return h;
}
}

int main() {
    void* first[] = {&storage.entities[0], &storage.entities[1]};
    void* second[] = {&storage.entities[0], &storage.entities[2]};
    assert(!Pickup_HasTarget(&pickup));
    Pickup_Start(0, first);
    assert(Pickup_HasTarget(&pickup) && pickup.target.id == 1);
    Pickup_Start(0, second);
    assert(pickup.target.id == 1);
    Pickup_Stop(0, second);
    assert(pickup.target.id == 1);
    Pickup_Stop(0, first);
    assert(!Pickup_HasTarget(&pickup));
    pickup.target.id = 17;
    assert(!Pickup_HasTarget(&pickup));
    Pickup_Start(0, second);
    assert(pickup.target.id == 2);
    Pickup_SetPendingActivation(&pickup, 0.25f);
    assert(pickup.pending && pickup.delay == 0.25f);
}
