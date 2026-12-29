#include "Entities/EntityProperties.h"
#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptContext.h"

struct FollowerProperties {
    PropertyDescriptor* unknown00[2];
    PropertyDescriptor* reversed;
    PropertyDescriptor* unknown0C[4];
    PropertyDescriptor* disabled;
    PropertyDescriptor* unknown20;
    PropertyDescriptor* initialKnot;
};

struct SplineVector { __vec2x32float__ xy, zw; } __attribute__((aligned(16)));
struct SplineBasis { SplineVector axes[3]; };

struct SplineFollower : Unresolved<0x2EC, 0x2F0, PropertyWriter> {
    virtual void SetDisabled(PropertyByte) = 0;
    virtual bool IsDisabled() const = 0;
    char unknown04[0x18];
    JPSGeneralEntity* owner;
    unsigned char disabled : 1;
    char unknown21[0x0F];
    char speed[0x20];
    char lookAt[0x10];
    EntityView* currentKnot;
    float progress;
    bool reversed;
    EntityView* lastPassed;
    EntityView* start;
    EntityView* end;
    bool branch;
    bool stopping;
    bool stopped;
    bool deadEnd;
    EntityView* stopStart;
    EntityView* stopEnd;
    float stopProgress;
    void* body;
    void* controller;
    void* motion;
    char unknown94[12];
    SplineVector position;
    SplineVector previous;
    SplineVector initial;
};

extern "C" {
extern FollowerProperties properties;
#if !defined(RANGE_SplinePrevious) && !defined(RANGE_HasMoved)
extern const float zero;
#endif
struct ParentLink;
ParentLink* GetParentLink(EntityView*);
JPSGeneralEntity* const& GetTarget(ParentLink*);
const float& GetSpeed(SplineFollower*);
bool PreviousSegment(SplineFollower*);
bool NextSegment(SplineFollower*);
void SetInitialSegmentInfo(SplineFollower*);
void InitComponent(SplineFollower*, EntityView*, void*, void*);
void* GetCharacterBody(EntityView*);
void* GetPhysicsMotion(EntityView*);
void* GetMotion(EntityView*);
void TeleportToKnot(SplineFollower*, EntityView*);

#ifdef RANGE_SplineNotify
void SendPassedKnotMessage(SplineFollower* self, EntityView* knot) {
    // A reversal or teleport allows a new notification for the same knot.
    if (knot && knot != self->lastPassed) {
        Handle owner = HandleFor(self->owner);
        self->lastPassed = knot;
        Handle target = HandleFor(knot);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.type = 0x1C;
        event.instigator = target.id;
        event.activator = owner.id;
        SendEvent(directory, &event, 0);
    }
}

void SendHoldingMessage(SplineFollower* self, EntityView* knot) {
    if (knot) {
        Handle owner = HandleFor(self->owner);
        Handle target = HandleFor(knot);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.type = 0x1D;
        event.instigator = target.id;
        event.activator = owner.id;
        SendEvent(directory, &event, 0);
    }
}
#endif

#ifdef RANGE_SplineSegment
void SetInitialSegmentInfo(SplineFollower* self) {
    self->start = self->end = self->currentKnot;
    if (self->reversed) {
        if (!PreviousSegment(self) && NextSegment(self))
            self->progress = zero;
    } else {
        NextSegment(self);
    }
}
#endif

#ifdef RANGE_SplineInit
void LoadFollowerProperties(SplineFollower* self) {
    self->ReadEntity(&properties.initialKnot->fields[0], &self->currentKnot, 0);
    self->ReadBool(&properties.reversed->fields[0], reinterpret_cast<PropertyByte*>(&self->reversed), 0);
    PropertyByte disabled = 0;
    self->ReadBool(&properties.disabled->fields[0], &disabled, 0);
    self->SetDisabled(disabled);
}

void PrepareFollower(SplineFollower* self, EntityView* owner, void* errors, void* assets) {
    InitComponent(self, owner, errors, assets);
    self->controller = GetCharacterBody(self->owner);
    if (!self->controller)
        self->body = GetPhysicsMotion(self->owner);
    else
        self->motion = GetMotion(self->owner);
}
#endif

#ifdef RANGE_SplineTeleport
void TeleportToPosition(SplineFollower* self, EntityView* start, EntityView* end, float progress) {
    TeleportToKnot(self, start);
    self->end = end;
    self->progress = progress;
}
#endif

#ifdef RANGE_SplineDisabled
void SetFollowerDisabled(SplineFollower* self, bool disabled) {
    EntityView* parent = 0;
    ParentLink* link = GetParentLink(self->owner);
    if (link) parent = GetTarget(link);
    if (!parent || disabled) self->disabled = disabled;
}
#endif

#ifdef RANGE_SplineStop
bool SetStopPosition(SplineFollower* self, EntityView* start, EntityView* end, float progress) {
    self->stopStart = start;
    self->stopEnd = end;
    self->stopProgress = progress;
    if (self->start == start && self->end == end) {
        float speed = GetSpeed(self);
        bool backwards = (speed < zero) != self->reversed;
        if ((backwards && self->progress < progress) || (!backwards && self->progress > progress)) {
            self->reversed = !self->reversed;
            self->lastPassed = 0;
            self->deadEnd = false;
        }
    }
    self->stopping = true;
    self->stopped = false;
    return true;
}
#endif

const float& ScalarStorage(void*);
void StoreScalar(void*, const float&);
JPSGeneralEntity* const& EntityStorage(void*);
JPSGeneralEntity* const& EmptyEntity();

#ifdef RANGE_SplineSpeed
void SetInitialSpeed(SplineFollower* self, const float& speed) {
    if (speed * ScalarStorage(self->speed) < zero) self->lastPassed = 0;
    StoreScalar(self->speed, speed);
}

JPSGeneralEntity* const& GetLookAtEntity(SplineFollower* self) {
    if (EntityStorage(self->lookAt)) {
        Handle target = HandleFor(EntityStorage(self->lookAt));
        if (!target.id) return EmptyEntity();
    }
    return EntityStorage(self->lookAt);
}
#endif

const PropertyByte& IsKeyframed(void*);
void* ControllerBody(void*);

#ifdef RANGE_SplineHardFrame
bool ShouldApplyHardKeyFrame(SplineFollower* self) {
    return (self->body && IsKeyframed(self->body)) ||
           (self->controller && (!self->motion || ControllerBody(self->controller)));
}
#endif

void CopyTransform(EntityView*, EntityView*, bool, bool);
void GetPosition(EntityView*, SplineVector*);
void GetRotation(EntityView*, SplineBasis*);
void MoveFollower(SplineFollower*, const SplineVector&, const SplineBasis&, float, bool);

#ifdef RANGE_SplineKnot
void TeleportToKnot(SplineFollower* self, EntityView* knot) {
    self->currentKnot = knot;
    self->progress = zero;
    self->lastPassed = 0;
    self->deadEnd = false;
    CopyTransform(self->owner, knot, true, true);
    GetPosition(self->owner, &self->position);
    self->previous = self->position;
    SetInitialSegmentInfo(self);
}
#endif

#ifdef RANGE_SplineWorld
void FollowerAddedToWorld(SplineFollower* self) {
    GetPosition(self->owner, &self->initial);
    self->position = self->previous = self->initial;
    if (self->IsDisabled()) {
        SplineBasis basis;
        GetRotation(self->owner, &basis);
        MoveFollower(self, self->initial, basis, zero, false);
    }
}
#endif

struct SplineKnot : ComponentProperties {};
struct SegmentNodes {
    JPSGeneralEntity* start;
    JPSGeneralEntity* end;
};
struct KnotProperties {
    PropertyDescriptor* unknown00[4];
    PropertyDescriptor* holdTime;
    PropertyDescriptor* unknown14;
    PropertyDescriptor* probability;
    PropertyDescriptor* unknown1C[4];
    PropertyDescriptor* branch;
};
struct SplineLimits {
    float origin, one;
    char unknown08[0x94];
    float epsilon;
};
#ifdef RANGE_SplinePrevious
extern const SplineLimits limits;
#endif
extern KnotProperties knotProperties;
SplineKnot* GetKnot(EntityView*);
bool FindPrevSplineSegment(SplineKnot*, SegmentNodes&);
JPSGeneralEntity* const& GetNextStopEntity(SplineKnot*);
const float& GetInitialHoldTime(SplineFollower*);
void SetInitialHoldTime(SplineFollower*, const float&);
void SendPassedKnotMessage(SplineFollower*, EntityView*);
void SendHoldingMessage(SplineFollower*, EntityView*);

#ifdef RANGE_SplinePrevious
bool PreviousSegment(SplineFollower* self) {
    const SplineLimits& tuning = limits;
    SplineKnot* knot = GetKnot(self->start);
    SegmentNodes nodes;
    if (knot && FindPrevSplineSegment(knot, nodes)) {
        self->start = nodes.start;
        self->end = nodes.end;
        self->branch = false;
        self->progress = tuning.one;
        self->currentKnot = self->start;
        SplineKnot* previous = GetKnot(self->start);
        // Infer the branch from the endpoint when following the segment backwards.
        if (static_cast<EntityView*>(GetNextStopEntity(previous)) != self->end) {
            EntityView* alternate;
            previous->ReadEntity(&knotProperties.branch->fields[0], &alternate, 0);
            if (alternate == self->end) self->branch = true;
        }
        SendPassedKnotMessage(self, self->end);
        if (GetInitialHoldTime(self) < tuning.epsilon) {
            float wait = tuning.origin;
            if (self->end)
                static_cast<EntityReader*>(self->end)->ReadFloat(knotProperties.holdTime->fields[0], wait, 0);
            SetInitialHoldTime(self, wait);
            if (tuning.origin != wait) SendHoldingMessage(self, self->end);
        }
        return true;
    }
    self->progress = tuning.origin;
    SendPassedKnotMessage(self, self->start);
    return false;
}
#endif

#ifdef RANGE_StoreDisabled
void SetFlag(void*, const PropertyByte&);

void StoreDisabled(SplineFollower* self, void* storage, const PropertyByte& disabled) {
    EntityView* parent = 0;
    ParentLink* link = GetParentLink(self->owner);
    if (link) parent = GetTarget(link);
    if (!parent || disabled)
        SetFlag(storage, disabled);
}
#endif

#ifdef RANGE_HasMoved
struct MovementConstants {
    float origin, one;
    char unknown08[0x30];
    float half;
    float unknown3C;
    double fallback;
};
extern const MovementConstants movement;
extern const float infinity;
float Distance(const SplineVector&,const SplineVector&);

bool HasMoved(SplineFollower* self) {
    const MovementConstants& c = movement;
    float distance;
    if (self->controller && !ControllerBody(self->controller) && self->motion) {
        float dz = reinterpret_cast<const float*>(&self->position)[2] - reinterpret_cast<const float*>(&self->previous)[2];
        float dx = reinterpret_cast<const float*>(&self->position)[0] - reinterpret_cast<const float*>(&self->previous)[0];
        float squared = dx * dx + dz * dz;
        float estimate = (float)__frsqrte(squared);
        float refined = __fmadds(__fnmsubs(squared,estimate * estimate,c.one),c.half * estimate,estimate);
        float inverse = (float)__fsel(refined,refined,c.fallback);
        distance = (float)__fsel(squared,squared * inverse,infinity);
    } else {
        distance = Distance(self->position,self->previous);
    }
    if (distance > c.one) return true;
    return false;
}
#endif

}
