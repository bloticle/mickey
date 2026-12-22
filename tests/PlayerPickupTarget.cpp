#define RANGE_PlayerPickupTarget
#include <cassert>
#include "../Code/Engine/Components/PlayerPickupComponent.cpp"

struct Entity : EntityView {
    unsigned id;
    explicit Entity(unsigned value) : id(value) {}
    void AddReference() {}
    void RemoveReference() {}
};
static PickupTargetView pickup;
static World storage = {};
static Entity entities[] = {Entity(0), Entity(1), Entity(2)};
extern "C" {
World* world = &storage;
EntityView* Resolve(World*, const Handle& h) {
    return h.id > 0 && h.id < 3 ? &entities[h.id] : 0;
}
EntityView* GetOwner(void* p) { return static_cast<Entity*>(p); }
PickupTargetView* GetPickup(EntityView*) { return &pickup; }
EntityView* GetEntity(void* p) { return static_cast<Entity*>(p); }
Inventory* GetInventory(EntityView* e) {
    // The callback only checks presence and never dereferences this test token.
    return e && static_cast<Entity*>(e)->id ? reinterpret_cast<Inventory*>(e) : 0;
}
Handle MakeHandle(World*, EntityView* e) {
    Handle h;
    h.id = static_cast<Entity*>(e)->id;
    return h;
}
}

int main() {
    void* first[] = {&entities[0], &entities[1]};
    void* second[] = {&entities[0], &entities[2]};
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
