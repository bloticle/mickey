#pragma abi_frame_align_16 off
struct Entity { virtual void AddReference() = 0; };
struct RefObject { virtual void DeleteThis() = 0; unsigned refs; };
struct Owner : RefObject, Entity {};
struct Position {
    float x, y, z, w;
    Position() {}
    Position(const Position& p) : x(p.x), y(p.y), z(p.z), w(p.w) {}
};
struct EntityHandle {
    unsigned id;
    EntityHandle(const EntityHandle& other) : id(other.id) {}
};
struct GuardianManager {
    char unknown00[0x1c];
    Owner* owner;
    char unknown20[0x20];
    EntityHandle* guardians;
    unsigned short count;
};

extern "C" {
struct World;
struct GuardianController;
extern World* world;
Entity* Resolve(World*,const EntityHandle&);
GuardianController* GetGuardianController(Entity*);
int IsIdle(GuardianController*);

int GetIndexOfFirstIdleGuardian(GuardianManager* self) {
    for (int i = 0; i < self->count; ++i) {
        const EntityHandle& guardian = self->guardians[(unsigned short)i];
        World* manager = world;
        Entity* entity = !guardian.id ? 0 : Resolve(manager, guardian);
        GuardianController* controller = GetGuardianController(entity);
        if (controller && IsIdle(controller)) return i;
    }
    return -1;
}
}
