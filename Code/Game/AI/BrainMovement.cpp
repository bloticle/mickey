#include "Scripting/ScriptArgs.h"

struct EntityDirectory;
struct LimitConfig { unsigned unknown; float maximum; };
struct MovementDriver;
struct MovementListener {
    virtual void Unknown08() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown1C() = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual void Unknown30() = 0;
    virtual void Unknown34() = 0;
    virtual void Unknown38() = 0;
    virtual void Notify() = 0;
};
struct Movement {
    char unknown00[0x14];
    void* settings;
    void* parameters;
    char unknown1C[0x1C];
    float current, limit;
    char unknown40[4];
    MovementListener* listener;
    char unknown48[4];
    MovementDriver* driver;
};
struct MovementDriver {
    char unknown00[8];
    Movement* owner;
    char unknown0C[8];
    float limit;
};
struct FloatSetting {
    unsigned unknown;
    bool active;
    float value;
};
struct MovementState {
    char unknown00[0x18];
    Movement* movement;
};
struct Controller {
    char unknown00[0x40];
    MovementState* state;
};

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
extern const float zero, defaultLimit;
extern const char brainEventType[], reachedEventType[];
extern Name limitKey;
void PopVector(ScriptArgs*, Position&);
void SendEvent(EntityDirectory*, MovementEvent*, int);
void Dispatch(EntityDirectory*, MovementEvent*, int);
Controller* FindController(EntityView*);
Movement* FindMovement(EntityView*);
Movement* GetMovement(EntityView*);
bool HasMovement(EntityView*);
void SetMovementLimit(Movement*, float);
LimitConfig* FindLimit(void*, const Name&, int);
void ApplyLimit(MovementDriver*, float);

#ifdef RANGE_MovementLookup
__declspec(noinline) Movement* FindMovement(EntityView* actor) {
    Controller* controller = FindController(actor);
    if (!controller) return 0;
    MovementState* state = controller->state;
    return state ? state->movement : 0;
}

Movement* GetMovement(EntityView* actor) {
    return FindMovement(actor);
}

bool HasMovement(EntityView* actor) {
    return FindMovement(actor) != 0;
}
#endif

#ifdef RANGE_MovementDriver
void ApplyLimit(MovementDriver* driver, float value) {
    if (value <= zero) return;
    LimitConfig* config = FindLimit(driver->owner->settings, limitKey, 1);
    if (!config) driver->limit = value;
    else if (value > config->maximum) driver->limit = config->maximum;
    else driver->limit = value;
}
#endif

#ifdef RANGE_MovementLimit
extern Name firstKey, secondKey;
FloatSetting* FindSetting(void*, const Name&, int);

void SetFirstSetting(Movement* movement, float value) {
    FloatSetting* setting = FindSetting(movement->parameters, firstKey, 1);
    setting->value = value;
    setting->active = true;
}

__declspec(noinline) void SetSecondSetting(Movement* movement, float value) {
    FloatSetting* setting = FindSetting(movement->parameters, secondKey, 1);
    setting->value = value;
    setting->active = true;
}

void ResetSecondSetting(Movement* movement) {
    SetSecondSetting(movement, zero);
}

float GetMovementLimit(Movement* movement) {
    return movement->limit;
}

void SetMovementLimit(Movement* movement, float limit) {
    LimitConfig* config = FindLimit(movement->settings, limitKey, 1);
    if (config && config->maximum < limit)
        limit = config->maximum;
    movement->limit = limit;
    ApplyLimit(movement->driver, limit);
    if (limit < movement->current)
        movement->current = limit;
}

void SetCurrentLimit(Movement* movement, float value) {
    LimitConfig* config = FindLimit(movement->settings, limitKey, 1);
    if (config && config->maximum < value)
        value = config->maximum;
    if (value <= movement->limit) {
        ApplyLimit(movement->driver, value);
        movement->current = value;
    }
}

void RestoreLimit(Movement* movement) {
    movement->current = movement->limit;
    ApplyLimit(movement->driver, movement->current);
}

void NotifyListener(Movement* movement) {
    if (movement->listener) movement->listener->Notify();
}

bool CanChangeMovement(Movement*) { return false; }
#endif

inline void RequireArgs(ScriptArgs& args, int count, const char* command) {
    CheckCount(args, count, command, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}

inline void DestroyMessage(Message* message) {
    if (message) ReleaseMessage(message, 0);
}

inline void RequireMinimum(ScriptArgs& args, int count, const char* command, unsigned supplied) {
    if (supplied < count) {
        Message storage;
        Message* message = &storage;
        InitMessage(message, message->text, sizeof(message->text),
                    "Too few arguments passed to %s - got %d, needed %d");
        Message& named = AddName(*message, command);
        Message& actual = AddUnsigned(named, supplied);
        Message& complete = AddNumber(actual, expectedArgs);
        ScriptError(&args, GetMessage(&complete));
        Message* cleanup = &storage;
        DestroyMessage(cleanup);
    }
}

inline void RequireCommand(ScriptArgs& args, int count, const char* command) {
    if (Count(&args) != count) {
        Message storage;
        Message* message = &storage;
        const char* format = "Wrong number of arguments passed to %s - got %d, expected %d";
        InitMessage(message, message->text, sizeof(message->text), format);
        Message& named = AddName(*message, command);
        Message& actual = AddNumber(named, Count(&args));
        Message& complete = AddNumber(actual, expectedArgs);
        ScriptError(&args, GetMessage(&complete));
        Message* cleanup = &storage;
        DestroyMessage(cleanup);
    }
}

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

#ifdef RANGE_Script_SendReachedPositionEvent
int Script_SendReachedPositionEvent(ScriptState* state) {
    ScriptArgs args = {state};
    RequireArgs(args, 1, "Script_SendReachedPositionEvent");
    Handle actor;
    PopHandle(&args, actor);
    World* registry = world;
    EntityView* entity = actor.id == 0 ? 0 : Resolve(registry, actor);
    if (!entity) return Finish(args);
    MovementEvent event;
    event.dispatchTable = reachedEventType;
    event.type = 13;
    event.actor = actor.id;
    event.activator = 0;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif

// Pending Wii .text+0x2d4d68. Excluded from the matching build.
#ifdef DRAFT_Script_ForceKamikaze
int Script_ForceKamikaze(ScriptState* state) {
    ScriptArgs args = {state};
    RequireCommand(args, 1, "Script_ForceKamikaze");
    Handle actor;
    PopHandle(&args, actor);
    World* registry = world;
    bool invalid = actor.id == 0;
    EntityView* resolved;
    if (invalid) resolved = 0;
    else resolved = Resolve(registry, actor);
    if (!resolved) return Finish(args);
    BrainCommand event;
    StartCommand(event, actor);
    BrainCommand* command = &event;
    ClearPosition(command->position);
    event.target = 0;
    event.action = BrainCommand::Explode;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif

// Pending Wii .text+0x2d53a4. Excluded from the matching build.
#ifdef DRAFT_Script_FacePoint
int Script_FacePoint(ScriptState* state) {
    ScriptArgs args = {state};
    RequireCommand(args, 2, "Script_FacePoint");
    Position position;
    PopVector(&args, position);
    EntityView* actor;
    PopEntityPointer(&args, actor);
    if (!actor) return Finish(args);
    BrainCommand event;
    event.actor = HandleFor(actor).id;
    event.type = 12;
    event.activator = 0;
    event.dispatchTable = brainEventType;
    event.target = 0;
    event.action = BrainCommand::FacePoint;
    event.position = position;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif

#ifdef RANGE_Script_QueueBrainEvent
int Script_QueueBrainEvent(ScriptState* state) {
    ScriptArgs args = {state};
    unsigned supplied = Count(&args);
    RequireMinimum(args, 2, "Script_QueueBrainEvent", supplied);
    Handle actor;
    int action = 0;
    Position position;
    ClearPosition(position);
    Handle target;
    int count = Count(&args);
    if (count > 3) PopHandle(&args, target);
    if (count > 2) {
        Position origin;
        ClearPosition(origin);
        position = origin;
        PopVector(&args, position);
    }
    if (count > 1) {
        int& message = action;
        message = 0;
        PopInt(&args, message);
    }
    if (count > 0) PopHandle(&args, actor);
    World* registry = world;
    bool invalid = actor.id == 0;
    EntityView* resolved;
    if (invalid) resolved = 0;
    else resolved = Resolve(registry, actor);
    if (!resolved) return Finish(args);
    BrainCommand event;
    StartCommand(event, actor);
    event.action = action;
    event.position = position;
    event.target = target.id;
    Dispatch(directory, &event, 0);
    return Finish(args);
}
#endif

// Pending Wii .text+0x2d4f20. Excluded from the matching build.
#ifdef DRAFT_Script_GoToPoint
int Script_GoToPoint(ScriptState* state) {
    ScriptArgs args = {state};
    unsigned supplied = Count(&args);
    RequireMinimum(args, 2, "Script_GoToPoint", supplied);
    Handle actor;
    Position position;
    float limit = defaultLimit;
    int count = Count(&args);
    if (count > 2) {
        float& speed = limit;
        speed = defaultLimit;
        PopFloat(&args, speed);
    }
    if (count > 1) PopVector(&args, position);
    if (count > 0) PopHandle(&args, actor);
    EntityView* entity = Lookup(actor);
    if (!entity) return Finish(args);
    if (!HasMovement(entity)) return Finish(args);
    SetMovementLimit(GetMovement(entity), limit);
    BrainCommand event;
    StartCommand(event, actor);
    event.target = 0;
    event.action = BrainCommand::GoToPoint;
    event.position = position;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif

// Pending Wii .text+0x2d5158. Excluded from the matching build.
#ifdef DRAFT_Script_GoToEntity
int Script_GoToEntity(ScriptState* state) {
    ScriptArgs args = {state};
    unsigned supplied = Count(&args);
    RequireMinimum(args, 2, "Script_GoToEntity", supplied);
    Handle actor, target;
    float limit = defaultLimit;
    int count = Count(&args);
    if (count > 2) {
        float& speed = limit;
        speed = defaultLimit;
        PopFloat(&args, speed);
    }
    if (count > 1) PopHandle(&args, target);
    if (count > 0) PopHandle(&args, actor);
    EntityView* entity = Lookup(actor);
    if (!entity) return Finish(args);
    if (!HasMovement(entity)) return Finish(args);
    SetMovementLimit(GetMovement(entity), limit);
    BrainCommand event;
    StartCommand(event, actor);
    BrainCommand* command = &event;
    ClearPosition(command->position);
    event.action = BrainCommand::GoToEntity;
    event.target = target.id;
    SendEvent(directory, &event, 0);
    return Finish(args);
}
#endif
}
