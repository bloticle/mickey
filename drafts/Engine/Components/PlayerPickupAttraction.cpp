#pragma fp_contract on
#pragma abi_frame_align_16 off
// Candidate REL .text 0x389464. Entity positions use paired-single arithmetic.
struct Entity;
struct EntityBase { virtual void unknown() = 0; unsigned refs; };
struct Entity { virtual void unknown() = 0; };
struct Owner : EntityBase, Entity {};
struct Handle {
    unsigned id;
    Handle() : id(0) {}
    Handle(const Handle& other) : id(other.id) {}
};
struct Pickup { char reserved[0x1c]; Owner* owner; };
struct World { char reserved[0x68]; Handle player; };
typedef __vec2x32float__ Pair;
struct __declspec(align(16)) Position { Pair xy, zw; };
struct Query {
    unsigned short type;
    unsigned player;
    unsigned flags;
    const void* dispatch;
    unsigned pickup;
    Query(const Handle& target);
};
struct PlayerComponent;
struct Constants {
    char unknown[12];
    float half;
    char pad[16];
    float one;
    char unused[0x17c];
    double zero;
};
extern "C" {
extern World* world;
extern const Constants constants;
extern const float infinity;
extern const char pickupDispatch[];
const bool& GetAutoAttracts(Pickup*);
const float& GetAutoAttractRadius(Pickup*);
Entity* Resolve(World*, const Handle&);
int IsPlayerReady(Entity*, int);
void GetPosition(Entity*, Position&);
PlayerComponent* GetPlayerComponent(Entity*);
int CheckPickup(Pickup*, Entity*);
Handle MakeHandle(World*, Entity*);
int TestPickup(PlayerComponent*, Query&);
}
inline Query::Query(const Handle& target) {
    unsigned owner = world->player.id;
    unsigned zero = 0;
    type = 0x34;
    player = owner;
    flags = zero;
    dispatch = pickupDispatch;
    pickup = target.id;
}
inline Handle GetHandle(World* manager, Entity* e) {
    if (!e) return Handle();
    return MakeHandle(manager, e);
}
inline float Distance(register Pair xyB, register Pair zwB, register Pair xyA, register Pair zwA, const Constants* pool) {
    volatile __declspec(align(16)) Position delta;
    register Pair squares, xy, zw;
    register float squared;
    asm {
        ps_sub xy, xyA, xyB
        ps_sub zw, zwA, zwB
    }
    delta.xy = xy;
    delta.zw = zw;
    asm {
        ps_mul squares, xy, xy
        ps_madd squares, zw, zw, squares
        ps_sum0 squared, squares, squares, squares
    }
    float x = (float)squared;
    float estimate = (float)__frsqrte(x);
    float refined = estimate + (pool->one - x * (estimate * estimate)) * (pool->half * estimate);
    float inverse = (float)__fsel(refined,refined,pool->zero);
    return (float)__fsel(x,x*inverse,infinity);
}
extern "C" int PlayerPickupComponent_CanAttract(Pickup* self) {
    register const Constants* pool = &constants;
    if (GetAutoAttracts(self)) {
        World* manager = world;
        Handle handle = manager->player;
        Entity* player = ((unsigned)__cntlzw(handle.id) >> 5) ? 0 : Resolve(manager, handle);
        if (IsPlayerReady(player, 1)) {
            float radius = GetAutoAttractRadius(self);
            __declspec(align(16)) Position pickupPosition, playerPosition;
            GetPosition(self->owner, pickupPosition);
            GetPosition(player, playerPosition);
            if (Distance(pickupPosition.xy, pickupPosition.zw,
                         playerPosition.xy, playerPosition.zw, pool) <= radius) {
                PlayerComponent* component = GetPlayerComponent(player);
                if (component) {
                    int alternative = CheckPickup(self, player);
                    register const Handle& target = GetHandle(world, self->owner);
                    Query query(target);
                    if (TestPickup(component, query) || alternative)
                        return 1;
                }
            }
        }
    }
    return 0;
}
