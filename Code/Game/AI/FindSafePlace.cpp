namespace {
struct Vector3 { float x, y, z; };
struct Actor { char unknown00[0x34]; Vector3 position; };
struct Driver {
    virtual void Unknown08() = 0;
    virtual void Notify(unsigned) = 0;
};
struct Context { char unknown00[0x14]; Actor* actor; Driver* driver; };
struct Danger {
    virtual void Unknown08() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown18() = 0;
    virtual unsigned char Ready() = 0;
    virtual unsigned char Active() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual void Unknown30() = 0;
    virtual void Unknown34() = 0;
    virtual void Unknown38() = 0;
    virtual void Unknown3C() = 0;
    virtual unsigned char Process() = 0;
    virtual bool HasDestination() = 0;
    unsigned id;
    Context* context;
    char unknown0c[0x1c];
    void* state;
    char unknown2c[0x24];
    Vector3* points;
    float* pointRadiusSquared;
    unsigned pointCount, pointCapacity;
    Actor** entities;
    float* entityRadiusSquared;
    unsigned entityCount, entityCapacity;
    int destination;
    Vector3 safePlace;
    char unknown80[8];
    bool stopped;
    float speed;
    bool safe, stopWhenSafe;
    int task;
};
struct SpeedLimit { unsigned type; float maximum; };
struct PathQuery {
    void* type;
    char unknown04[0x6c];
    void* manager;
    unsigned result;
    Vector3 location;
    float cost;
    unsigned flags;
};
struct Allocator {
    virtual void Unknown08() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown18() = 0;
    virtual int Allocate(unsigned, void**) = 0;
};
}

extern "C" {
extern const float zero, unlimited;
extern const char speedKey[], managerType[];
extern char queryType[];
extern Vector3 emptyLocation;
extern Allocator* allocator;
extern void (*onAllocation)(void*, unsigned, int);
extern void* engine;
SpeedLimit* FindLimit(Actor*, const char*, int);
void Stop(void*);
void Reset(void*);
PathQuery* ConstructPathQuery(PathQuery*);
void InitQueryBase(PathQuery*);
unsigned char SetupQueryBase(PathQuery*);
void* GetManager(void*, const char*);

#ifdef RANGE_AddDangerEntity
bool AddDangerEntity(Danger* self, Actor* entity, float radius) {
    if (entity == self->context->actor) return false;
    if (self->entityCount >= self->entityCapacity) return false;
    self->entities[self->entityCount] = entity;
    if (unlimited != radius)
        self->entityRadiusSquared[self->entityCount] = radius * radius;
    else
        self->entityRadiusSquared[self->entityCount] = unlimited;
    ++self->entityCount;
    return true;
}
#endif

#ifdef RANGE_SetDangerSpeed
void SetDangerSpeed(Danger* self, float speed) {
    if (speed <= zero) return;
    SpeedLimit* limit = FindLimit(self->context->actor, speedKey, 1);
    if (!limit) self->speed = speed;
    else if (speed > limit->maximum) self->speed = limit->maximum;
    else self->speed = speed;
}
#endif

#ifdef RANGE_NeedsSafePlace
bool NeedsSafePlace(Danger* self) {
    return !self->HasDestination();
}
#endif

#ifdef RANGE_HasSafePlace
bool HasSafePlace(Danger* self) {
    return self->destination != -1;
}
#endif

#ifdef RANGE_UpdateEscape
bool UpdateEscape(Danger* self) {
    if (self->Ready() == 1 && self->Active() == 1) {
        if (!self->stopped) {
            if (!self->Process())
                self->context->driver->Notify(self->id);
        } else {
            Stop(self->state);
        }
        return true;
    }
    Reset(self->state);
    return false;
}
#endif

#ifdef RANGE_CreatePathQuery
PathQuery* CreatePathQuery() {
    void* memory = 0;
    int status = allocator->Allocate(sizeof(PathQuery), &memory);
    if (onAllocation) onAllocation(memory, sizeof(PathQuery), status);
    PathQuery* query = static_cast<PathQuery*>(memory);
    if (query) query = ConstructPathQuery(query);
    return query;
}
#endif

#ifdef RANGE_ConstructPathQuery
PathQuery* ConstructPathQuery(PathQuery* self) {
    InitQueryBase(self);
    self->type = queryType;
    self->manager = 0;
    self->result = -1;
    self->location = emptyLocation;
    self->cost = unlimited;
    self->flags = 0;
    return self;
}
#endif

#ifdef RANGE_SetupPathQuery
bool SetupPathQuery(PathQuery* self) {
    if (!SetupQueryBase(self)) return false;
    self->manager = GetManager(engine, managerType);
    return true;
}
#endif

}
