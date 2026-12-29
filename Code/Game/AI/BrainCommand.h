#pragma once
#include "Scripting/ScriptArgs.h"

struct EntityDirectory;
typedef __vec2x32float__ Pair;
struct Position { Pair xy, zw; } __attribute__((aligned(16)));
struct MovementEvent {
    unsigned short type;
    unsigned actor, activator;
    const void* dispatchTable;
};
struct BrainCommand : MovementEvent {
    enum Action { GoToPoint, GoToEntity, FacePoint, FaceEntity, Explode };
    int action;
    Position position;
    unsigned target;
};

extern "C" {
extern int expectedArgs;
extern EntityDirectory* directory;
extern const float zero;
extern const char brainEventType[];
void SendEvent(EntityDirectory*, MovementEvent*, int);

inline EntityView* Lookup(const Handle& actor) {
    World* registry = world;
    bool empty = actor.id == 0;
    return empty ? 0 : Resolve(registry, actor);
}

inline void StartCommand(BrainCommand& event, const Handle& actor) {
    unsigned empty = 0;
    event.type = 12;
    event.actor = actor.id;
    event.activator = empty;
    event.dispatchTable = brainEventType;
}

inline void ClearPosition(Position& position) {
    position.xy = (Pair)zero;
    position.zw = (Pair)zero;
}

inline int Finish(ScriptArgs& args) {
    ReleaseArgs(&args, -1);
    return 0;
}
}
