#include "Entities/EntityLookup.h"

namespace {
struct Vector { __vec2x32float__ xy, zw; } __attribute__((aligned(16)));
struct Task {
    void* type;
    unsigned state;
    char events[0x20];
};
struct Facing : Task {
    unsigned target;
    Vector position;
    float angle;
};
struct ApproachArgs {
    unsigned target;
    Vector position;
    float distance, speed, timeout;
};
struct Approach : Task {
    unsigned target;
    Vector position;
    float distance, speed;
    bool done, stopped, hasPosition;
    unsigned path;
    float timeout;
};
struct PursuitArgs {
    unsigned target, source;
    float limit;
    bool enabled;
    float speed;
    bool follow;
};
struct Pursuit : Task {
    unsigned target, source;
    bool enabled;
    float speed, limit;
    bool follow;
    float elapsed;
    unsigned char stopped;
};
}

extern "C" {
extern const float invalid, zero;
extern char taskType[], facingType[], approachType[], pursuitType[];
void InitEvents(void*);
Task* InitTask(Task*);

#ifdef RANGE_InitTask
Task* InitTask(Task* self) {
    self->type = taskType;
    self->state = 0;
    InitEvents(self->events);
    return self;
}
#endif

#ifdef RANGE_FacePosition
Facing* FacePosition(Facing* self, const Vector& position) {
    InitTask(self);
    self->type = facingType;
    self->target = 0;
    self->position = position;
    self->angle = invalid;
    return self;
}
#endif

#ifdef RANGE_FaceActor
Facing* FaceActor(Facing* self, const Handle& actor) {
    InitTask(self);
    self->type = facingType;
    self->target = actor.id;
    self->angle = invalid;
    return self;
}
#endif

#ifdef RANGE_FaceAngle
Facing* FaceAngle(Facing* self, float angle) {
    InitTask(self);
    self->type = facingType;
    self->target = 0;
    self->angle = angle;
    return self;
}
#endif

#ifdef RANGE_InitApproach
Approach* InitApproach(Approach* self, const ApproachArgs& args) {
    InitTask(self);
    self->type = approachType;
    self->target = args.target;
    self->position = args.position;
    self->distance = args.distance;
    self->speed = args.speed;
    self->done = false;
    self->stopped = false;
    self->hasPosition = false;
    self->path = 0;
    self->timeout = args.timeout;
    return self;
}
#endif

#ifdef RANGE_InitPursuit
Pursuit* InitPursuit(Pursuit* self, const PursuitArgs& args) {
    InitTask(self);
    self->type = pursuitType;
    self->target = args.target;
    self->source = args.source;
    self->enabled = args.enabled;
    self->speed = args.speed;
    self->limit = args.limit;
    self->follow = args.follow;
    self->elapsed = zero;
    self->stopped = false;
    return self;
}
#endif

struct Movement;
struct RefCounted { virtual void AddRef() = 0; int refs; };
struct Actor : RefCounted, EntityView {};
struct BrainOwner { char unknown00[0x28]; Actor* actor; };
struct Context { BrainOwner* brain; };
struct Tick { BrainOwner* brain; float delta; };
struct Move : Task { char unknown28[0x18]; bool done; };
struct TaskGroup {
    void* type;
    Task *current, *previous, *pending;
    float elapsed;
    bool active;
    char unknown15[3];
    char events[0x20];
};
extern char groupType[];
Movement* GetMovement(EntityView*);
void StopMoving(Movement*);
void ReleasePath(Movement*, unsigned);
void ResetMovement(Movement*);
void EndPursuit(Pursuit*, bool);
bool EvaluateFacing(Facing*, Context*, float&);

#ifdef RANGE_CheckFacing
bool CheckFacing(Facing* self, Context* context) {
    float angle;
    return EvaluateFacing(self, context, angle);
}
#endif

#ifdef RANGE_ExitMove
void ExitMove(Move*, Context* context) {
    Movement* movement = GetMovement(context->brain->actor);
    StopMoving(movement);
    ResetMovement(movement);
}
#endif

#ifdef RANGE_ExitApproach
void ExitApproach(Approach* self, Context* context) {
    Movement* movement = GetMovement(context->brain->actor);
    if (self->path) {
        Movement* owner = GetMovement(context->brain->actor);
        ReleasePath(owner, self->path);
        self->path = 0;
    }
    ResetMovement(movement);
}
#endif

#ifdef RANGE_SetApproachPosition
void SetApproachPosition(Approach* self, const Vector& position) {
    self->position = position;
    self->hasPosition = true;
}
#endif

#ifdef RANGE_UpdatePursuit
bool UpdatePursuit(Pursuit* self, Tick* tick) {
    float delta = tick->delta;
    self->elapsed += delta;
    if (self->elapsed > self->limit)
        EndPursuit(self, true);
    return self->stopped != 0;
}
#endif

#ifdef RANGE_InitTaskGroup
TaskGroup* InitTaskGroup(TaskGroup* self) {
    self->type = groupType;
    self->current = 0;
    self->previous = 0;
    self->pending = 0;
    self->elapsed = zero;
    self->active = false;
    InitEvents(self->events);
    return self;
}
#endif
}
