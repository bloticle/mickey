// Target handle and event callbacks, EM1 REL .text 0x38A0F8..0x38A2C0.

struct Entity;
struct World;
struct Handle { unsigned id; Handle() : id(0) {} Handle(const Handle& other) : id(other.id) {} };

struct PickupTargetView {
    char pad[0x5c];
    float delay;
    unsigned char pending;
    char unknown[15];
    Handle target;
};
extern "C" {
extern World* world;
Entity* Resolve(World*, const Handle&);
__declspec(noinline) int Pickup_HasTarget(const PickupTargetView* self) {
    int valid = self->target.id != 0;
    if (valid) {
        World* manager = world;
        Entity* entity = self->target.id == 0 ? 0 : Resolve(manager, self->target);
        valid = entity != 0;
    }
    return valid;
}
__declspec(noinline) void Pickup_SetTarget(PickupTargetView* self, const Handle& handle) { self->target.id = handle.id; }
__declspec(noinline) void Pickup_ClearTarget(PickupTargetView* self) { self->target.id = 0; }
__declspec(noinline) void Pickup_ClearMatchingTarget(PickupTargetView* self, const Handle& target) {
    if (target.id == self->target.id)
        Pickup_ClearTarget(self);
}


Entity* GetOwner(void*);
PickupTargetView* GetPickup(Entity*);
Entity* GetEntity(void*);
int IsValid(Entity*);
Handle MakeHandle(World*, Entity*);
inline Handle GetHandle(World* manager, Entity* entity) {
    if (!entity) return Handle();
    return MakeHandle(manager, entity);
}
__declspec(noinline) void Pickup_Start(void*, void** args) {
    PickupTargetView* self = GetPickup(GetOwner(args[0]));
    if (!Pickup_HasTarget(self)) {
        Entity* entity = GetEntity(args[1]);
        if (IsValid(entity)) {
            World* manager = world;
            Pickup_SetTarget(self, GetHandle(manager, entity));
        }
    }
}
__declspec(noinline) void Pickup_Stop(void*, void* const* args) {
    void* arg = *args;
    PickupTargetView* self = GetPickup(GetOwner(arg));
    if (Pickup_HasTarget(self)) {
        Entity* entity = GetEntity(args[1]);
        World* manager = world;
        Pickup_ClearMatchingTarget(self, GetHandle(manager, entity));
    }
}
__declspec(noinline) void Pickup_SetPendingActivation(PickupTargetView* self, float delay) {
    self->delay = delay;
    self->pending = 1;
}
}
