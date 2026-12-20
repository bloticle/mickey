#include "MickeyPlayerMotionHeights.h"

extern "C" {
extern const float stateGrace;
extern const float jumpTolerance;
int PreviousState(MotionProperties*);
int CurrentState(MotionProperties*);
void OnDoubleJumpStop(MotionProperties*);
void GetPosition(EntityView*, Position&);
void BaseMove(MotionProperties*, float, EntityView*, bool, bool);

void Motion_MoveCharacter(MotionProperties* self, float dt, EntityView* entity, bool a, bool b) {
    if (PreviousState(self) == 8 && CurrentState(self) != 8)
        self->stateTimer = stateGrace;

    if (self->doubleJump) {
        float minTime;
        self->ReadFloat(motionProperties[25]->name, minTime, 0);
        if (CurrentState(self) != 1 && CurrentState(self) != 2) {
            OnDoubleJumpStop(self);
        } else if (self->timer.Elapsed() > minTime) {
            Position position;
            GetPosition(self->owner, position);
            if (self->jumpHeight - jumpTolerance > position.y)
                OnDoubleJumpStop(self);
        }
    }
    BaseMove(self, dt, entity, a, b);
}


float Motion_GetNewDoubleJumpHeight(const MotionProperties* motion) {
    float value;
    motion->ReadFloat(motionProperties[4]->name, value, 0);
    float scale = motion->scale;
    return value * scale;
}
float Motion_GetDoubleJumpAddedHeight(const MotionProperties* motion) {
    float value;
    motion->ReadFloat(motionProperties[3]->name, value, 0);
    float scale = motion->scale;
    return value * scale;
}
float Motion_GetStompHeight(const MotionProperties* motion) {
    float value;
    motion->ReadFloat(motionProperties[0]->name, value, 0);
    float scale = motion->scale;
    return value * scale;
}
}
