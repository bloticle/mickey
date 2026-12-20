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
void GetPosition(Entity*, Position&);
EntityHandle GetNearestEnemyAI(GuardianManager*, const Position&);
int Unleash(GuardianManager*, const EntityHandle&, const EntityHandle&, int);
__declspec(noinline) int GetIndexOfFirstIdleGuardian(GuardianManager*);

void GuardianManager_UnleashGuardians(GuardianManager* self) {
    __declspec(align(16)) Position origin;
    GetPosition(self->owner, origin);
    for (int i = 0; i < self->count; ++i) {
        EntityHandle target = GetNearestEnemyAI(self, origin);
        Unleash(self, self->guardians[(unsigned short)i], target, 1);
    }
}

void GuardianManager_UnleashOneGuardian(GuardianManager* self) {
    int index = GetIndexOfFirstIdleGuardian(self);
    if (index != -1) {
        __declspec(align(16)) Position origin;
        GetPosition(self->owner, origin);
        EntityHandle target = GetNearestEnemyAI(self, origin);
        Unleash(self, self->guardians[(unsigned short)index], target, 1);
    }
}
}
