#include "Components/ComponentProperties.h"
#include "Entities/EntityLookup.h"
#include "Entities/GeneralEntityView.h"
#include "ReferenceCount.h"

namespace {
struct Point { float x,y,z; };
struct Position { float x,y,z,w; } __attribute__((aligned(16)));
struct BodyShape : ReferenceCounted {
    unsigned references;
    char unknown08[0x14];
    float height;
};
struct MotionState;
struct AICharacter {
    char unknown00[0x40];
    MotionState* state;
};
struct PhysicsMotion {
    char unknown00[0x94];
    unsigned count;
    MotionState* states[1];
};
struct BrainBase { virtual void Unknown() = 0; char unknown04[8]; };
struct BrainView : BrainBase, PropertyInterface {
    char unknown10[0x60];
    Handle mostValuedTarget;
    bool canReachMostValuedTarget;
};
struct Waypoint {
    char unknown00[8];
    Point position;
    float radius;
};
struct Navigation : Unresolved<8,0x40> {
    virtual void SetWaypoint(Waypoint*) = 0;
    char unknown04[0x3dc];
    Waypoint fallback;
};
struct MovementListener : Unresolved<8,0x30> {
    virtual void Start() = 0;
    virtual void Stop() = 0;
};
struct SteeringListener : MovementListener {
    char unknown04[0x8c];
    bool active, option;
};
struct ReachEntry {
    const void* dispatch;
    char unknown04[0xc];
    unsigned target;
    int unknown14;
};
struct MovementEvent {
    unsigned short type;
    unsigned actor, activator;
    const void* dispatch;
};
struct MovementView : Unresolved<8,0x2c> {
    virtual unsigned char TestMove(const Position&, Position&, float) = 0;
    virtual void Unknown30() = 0;
    virtual void Unknown34() = 0;
    virtual void Unknown38() = 0;
    virtual void Unknown3C() = 0;
    virtual void Reset() = 0;
    char unknown04[8];
    void* context;
    char unknown10[0xc];
    bool reachable;
    Handle reachTarget;
    ReachEntry* unreachable;
    unsigned short count;
    char unknown2a[2];
    BrainView* brain;
    Waypoint* waypoint;
    bool useFallback;
    char unknown35[0xf];
    MovementListener* listener;
    char unknown48[4];
    void* driver;
    SteeringListener* steering;
    Navigation* navigation;
};
struct FloatSetting {
    unsigned unknown00;
    bool active;
    float value;
};
struct Steering {
    char unknown00[0xc];
    FloatSetting* first;
    FloatSetting* second;
};
}

extern "C" {
extern const float zero, heightFactor, searchRadius;
extern PropertyDescriptor* descriptors[];
MovementView* FindMovement(EntityView*);
MovementView* GetMovement(EntityView*);
bool HasMovement(EntityView*);
BrainView* GetBrain(EntityView*);
AICharacter* GetAICharacter(EntityView*);
void* GetCamera(EntityView*);
MotionState* CameraMotion(void*);
PhysicsMotion* GetPhysicsMotion(EntityView*);
void* GetCharacterBody(EntityView*);
void** BodyObject(void*);
BodyShape** ShapeFor(void*);
void GetPosition(EntityView*, Position&);
float GetCharacterHeight(EntityView*);
void* GetSkeleton(EntityView*);
void SetInt(void*, int, int);
int GetInt(void*, int);
void ReadRadius(MovementView*, float&);
void WriteRadius(MovementView*, float);
void WriteDestination(MovementView*, const Point&);
bool IsOutsideReach(MovementView*, Handle);
void* GetArsenal(EntityView*);
void ReadWeaponRange(void*, float&, float&, bool);
void* GetNavigator(World*);
void ToPoint(const Position&, Point&);
bool QueryNavigation(void*, const Point&, float, int&, int&);
void UseFallback(MovementView*);
float BaseRadius(MovementView*);

#ifdef RANGE_FindMovementByHandle
MovementView* FindMovementByHandle(const Handle& actor) {
    EntityView* entity = ResolveEntity(actor);
    if (!entity) return 0;
    return FindMovement(entity);
}
#endif

#ifdef RANGE_FindMotionState
MotionState* FindMotionState(EntityView* actor) {
    if (!actor) return 0;
    AICharacter* ai = GetAICharacter(actor);
    if (ai) return ai->state;
    void* camera = GetCamera(actor);
    if (camera) return CameraMotion(camera);
    PhysicsMotion* motion = GetPhysicsMotion(actor);
    if (motion) {
        for (unsigned i = 0; i < motion->count; ++i) {
            MotionState* state = motion->states[i];
            if (state) return state;
        }
    }
    return 0;
}
#endif

#ifdef RANGE_GetCharacterHeight
float GetCharacterHeight(EntityView* actor) {
    BodyShape* shape = *ShapeFor(*BodyObject(GetCharacterBody(actor)));
    if (shape) IncrementReference(shape->references);
    float height = shape->height;
    if (shape && !DecrementReference(shape->references))
        shape->DeleteThis();
    return height;
}
#endif

#ifdef RANGE_CheckMove
bool CheckMove(EntityView* actor, const Position& start, Position& end, float distance) {
    if (HasMovement(actor))
        return GetMovement(actor)->TestMove(start, end, distance) == 1;
    return false;
}
#endif

#ifdef RANGE_GetTargetCenter
void GetTargetCenter(Position* out, EntityView* actor, EntityView* target) {
    if (actor && target) {
        float height = GetCharacterHeight(actor);
        GetPosition(target, *out);
        out->y += heightFactor * height;
    }
}
#endif

#ifdef RANGE_SetMovementAnimation
void SetMovementAnimation(EntityView* actor, int value) {
    SetInt(GetSkeleton(actor), 20, value);
}
#endif

#ifdef RANGE_GetMovementAnimation
int GetMovementAnimation(EntityView* actor) {
    return GetInt(GetSkeleton(actor), 20);
}
#endif

#ifdef RANGE_IsTargetWithinHeight
bool IsTargetWithinHeight(EntityView* actor, const Handle& target) {
    float height = GetCharacterHeight(actor);
    Position destination, origin;
    GetPosition(ResolveEntity(target), destination);
    GetPosition(actor, origin);
    return (float)__fabs(destination.y - origin.y) < height;
}
#endif

#ifdef RANGE_GetDestinationRadius
float GetDestinationRadius(EntityView* actor) {
    MovementView* movement = FindMovement(actor);
    if (!movement) return zero;
    float radius;
    ReadRadius(movement, radius);
    return radius;
}
#endif

#ifdef RANGE_ApplyAlternateRadius
void ApplyAlternateRadius(EntityView* actor) {
    MovementView* movement = FindMovement(actor);
    if (movement) {
        float radius;
        GetBrain(actor)->ReadFloat(&descriptors[3]->fields[0], &radius, 0);
        WriteRadius(movement, radius);
    }
}
#endif

#ifdef RANGE_SetDestinationRadius
void SetDestinationRadius(EntityView* actor, float radius) {
    MovementView* movement = FindMovement(actor);
    if (movement) WriteRadius(movement, radius);
}
#endif

#ifdef RANGE_ApplyBaseRadius
void ApplyBaseRadius(EntityView* actor) {
    MovementView* movement = FindMovement(actor);
    if (movement) {
        float radius;
        GetBrain(actor)->ReadFloat(&descriptors[2]->fields[0], &radius, 0);
        WriteRadius(movement, radius);
    }
}
#endif

#ifdef RANGE_SetDestinationPoint
void SetDestinationPoint(EntityView* actor, const Point& point) {
    MovementView* movement = FindMovement(actor);
    if (movement) WriteDestination(movement, point);
}
#endif

#ifdef RANGE_IsTargetOutsideReach
bool IsTargetOutsideReach(EntityView* actor, EntityView* target) {
    BrainView* brain = GetBrain(actor);
    Handle handle = HandleFor(target);
    if (handle.id == brain->mostValuedTarget.id)
        return !brain->canReachMostValuedTarget;
    MovementView* movement = FindMovement(actor);
    if (!movement) return true;
    return IsOutsideReach(movement, handle);
}
#endif

#ifdef RANGE_GetWeaponRange
float GetWeaponRange(EntityView* actor) {
    float range = zero;
    if (actor) {
        void* arsenal = GetArsenal(actor);
        if (arsenal) {
            float other = zero;
            ReadWeaponRange(arsenal, range, other, true);
        }
    }
    return range;
}
#endif

#ifdef RANGE_CheckActorNavigation
bool CheckActorNavigation(EntityView* actor) {
    void* navigator = GetNavigator(world);
    Position position;
    GetPosition(actor, position);
    Point point;
    ToPoint(position, point);
    int first, second;
    return QueryNavigation(navigator, point, searchRadius, first, second);
}
#endif

#ifdef RANGE_ReadSteeringValue
float ReadSteeringValue(Steering* steering) {
    return steering->first->value;
}
#endif

#ifdef RANGE_WriteSteeringValue
void WriteSteeringValue(Steering* steering, float value) {
    FloatSetting* setting = steering->first;
    setting->value = value;
    setting->active = true;
}
#endif

#ifdef RANGE_ReadSecondSteeringValue
float ReadSecondSteeringValue(Steering* steering) {
    return steering->second->value;
}
#endif

#ifdef RANGE_InitMovementPoint
void InitMovementPoint(Point* point, float x, float y, float z) {
    point->x = x;
    point->y = y;
    point->z = z;
}
#endif

#ifdef RANGE_SetMovementContext
bool SetMovementContext(MovementView* movement, void* context) {
    movement->context = context;
    return true;
}
#endif

#ifdef RANGE_ReadWaypoint
void ReadWaypoint(MovementView* movement, Point& position, float& radius) {
    Waypoint* waypoint = movement->waypoint;
    if (waypoint) {
        position.x = waypoint->position.x;
        bool fallback = movement->useFallback;
        position.y = waypoint->position.y;
        position.z = waypoint->position.z;
        radius = waypoint->radius;
        if (fallback)
            radius = zero;
    }
}
#endif

#ifdef RANGE_ReadDestination
void ReadDestination(MovementView* movement, Point& position) {
    Waypoint* waypoint = movement->waypoint;
    if (waypoint) {
        position.x = waypoint->position.x;
        position.y = waypoint->position.y;
        position.z = waypoint->position.z;
    }
}
#endif

#ifdef RANGE_AlternateRadius
float AlternateRadius(MovementView* movement) {
    BrainView* brain = movement->brain;
    if (!brain) return zero;
    float radius = zero;
    brain->ReadFloat(&descriptors[3]->fields[0], &radius, 0);
    if (radius < zero) return BaseRadius(movement);
    return radius;
}
#endif

void SelectListener(MovementView*, MovementListener*);
void PrepareSteering(SteeringListener*);
JPSGeneralEntity* GetMovementOwner(MovementView*);
void SendMovementEvent(MovementView*, unsigned short);
extern void* directory;
extern const char reachedEventType[], reachEntryType[];
void SendEvent(void*, MovementEvent*, int);
void* FindMotionByHandle(const Handle&);
void SetSteeringTarget(SteeringListener*, void*, float);
void ResetDriver(void*);
void MovementFailed(MovementView*);
void StartMovement(MovementView*, const Position&, float);
bool ReadReachCache(MovementView*, bool&, Handle);
void InitEntry(ReachEntry*);

#ifdef RANGE_ClearMovementListener
void ClearMovementListener(MovementView* movement) {
    movement->Reset();
    if (movement->listener) {
        movement->listener->Stop();
        movement->listener = 0;
    }
}
#endif

#ifdef RANGE_SelectListener
void SelectListener(MovementView* movement, MovementListener* next) {
    if (next != movement->listener && next) {
        if (movement->listener)
            movement->listener->Stop();
        movement->listener = next;
        next->Start();
    }
}
#endif

#ifdef RANGE_ActivateSteering
void ActivateSteering(MovementView* movement, bool option) {
    PrepareSteering(movement->steering);
    movement->steering->option = option;
    SelectListener(movement, movement->steering);
}
#endif

#ifdef RANGE_TryStartMovement
void TryStartMovement(MovementView* movement, const Position& position, float distance) {
    ResetDriver(movement->driver);
    Position goal;
    if (!movement->TestMove(position, goal, distance))
        MovementFailed(movement);
    else
        StartMovement(movement, goal, distance);
}
#endif

#ifdef RANGE_SendMovementEvent
void SendMovementEvent(MovementView* movement, unsigned short type) {
    MovementEvent event;
    event.dispatch = reachedEventType;
    event.actor = 0;
    event.activator = 0;
    event.type = type;
    Handle owner = HandleFor(GetMovementOwner(movement));
    event.actor = owner.id;
    SendEvent(directory, &event, 0);
}
#endif

#ifdef RANGE_MovementSucceeded
void MovementSucceeded(MovementView* movement) {
    movement->Reset();
    SendMovementEvent(movement, 112);
}
#endif

#ifdef RANGE_MovementFailed
void MovementFailed(MovementView* movement) {
    movement->Reset();
    SendMovementEvent(movement, 111);
}
#endif

#ifdef RANGE_TrackMotion
void TrackMotion(MovementView* movement, const Handle& target, float distance) {
    void* state = FindMotionByHandle(target);
    if (state)
        SetSteeringTarget(movement->steering, state, distance);
}
#endif

#ifdef RANGE_ReadReachCache
bool ReadReachCache(MovementView* movement, bool& reachable, Handle target) {
    if (target.id == movement->reachTarget.id) {
        reachable = movement->reachable;
        return true;
    }
    return false;
}
#endif
}
