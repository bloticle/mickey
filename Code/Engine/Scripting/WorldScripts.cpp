#include "GameClock.h"
#include "Scripting/ScriptContext.h"
#include "Components/ComponentProperties.h"

struct Session {
    char unknown00[0x66];
    bool quit, ending;
};
struct NamedEntity : Unresolved<8, 0x20> {
    virtual ReturnedName GetName() = 0;
};
struct GroupIterator {
    void* group;
    void* current;
    GroupIterator(const GroupIterator&);
};
enum UserEvent { FireUser1 = 20, FireUser2, FireUser3, FireUser4, AdvanceBossStage = 45 };
extern "C" {
extern int expectedArgs;
extern Session* session;
GroupIterator FindGroup(EntityDirectory*, const Name&);
void NextMember(GroupIterator*);
void PushFloat(ScriptArgs*, float);
void PushVector(ScriptArgs*, const ScriptVector&);
void PushString(ScriptArgs*, const char*);
void SetPaused(GameClock*, bool);
bool WasQuit(Session*);
bool WasEnd(Session*);
void SetEnding(Session*, bool);
Handle FindEntity(World*, const Name&);
void Destroy(World*, const Handle&);
bool Character(World*, const Handle&);
bool Alive(EntityView*, bool);
void Velocity(EntityView*, ScriptVector&);
void GetBasisAxis(EntityView*, ScriptVector&, int);
float GetEntityScale(EntityView*);
void SetEntityScale(EntityView*, float);
PropertyInterface* GetInventory(EntityView*);
int ReadTickets(PropertyInterface*);
void ResetTickets(PropertyInterface*);

#ifdef RANGE_GameSession
bool WasQuit(Session* game) { return game->quit; }
void SetEnding(Session* game, bool ending) { game->ending = ending; }
bool WasEnd(Session* game) { return game->ending; }
#endif

#ifdef RANGE_GamePause
void SetPaused(GameClock* clock, bool value) { clock->paused = value; }
#endif

#ifdef RANGE_TicketCount
extern PropertyDescriptor* inventoryProperties[];
extern const float zero;
void SetAmount(PropertyInterface*, const Name*, float);

int ReadTickets(PropertyInterface* inventory) {
    float amount;
    inventory->ReadFloat(&inventoryProperties[6]->fields[0], &amount, 0);
    return (int)amount;
}
void ResetTickets(PropertyInterface* inventory) {
    SetAmount(inventory, &inventoryProperties[6]->fields[0], zero);
}
#endif

#ifdef RANGE_DialogOptions
int ShowDialog(ScriptState*, bool);
int DialogBox(ScriptState* state) { return ShowDialog(state, true); }
int DialogBoxNoPause(ScriptState* state) { return ShowDialog(state, false); }
#endif

#ifdef RANGE_DialogChoices
int ShowChoices(ScriptState*, bool);
int DialogBoxAdvanced(ScriptState* state) { return ShowChoices(state, true); }
int DialogBoxAdvancedNoPause(ScriptState* state) { return ShowChoices(state, false); }
int YesNoDialogBox(ScriptState* state) { return ShowChoices(state, true); }
int YesNoDialogBoxNoPause(ScriptState* state) { return ShowChoices(state, false); }
#endif

inline EntityView* Player() {
    World* registry = world;
    Handle player = registry->player;
    return player.id == 0 ? 0 : Resolve(registry, player);
}

inline void Fire(const Handle& actor, UserEvent type) {
    ScriptEvent event;
    event.dispatch = eventTable;
    event.type = type;
    event.instigator = actor.id;
    event.activator = actor.id;
    SendEvent(directory, &event, 0);
}

inline void CheckArguments(ScriptArgs& args, int count, const char* name) {
    CheckCount(args, count, name, expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
}
inline int Finish(ScriptArgs& args, int results) {
    ReleaseArgs(&args, -1);
    return results;
}

#ifdef RANGE_Script_GetSelf
int Script_GetSelf(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "CallF_GetSelf");
    Handle copy = context->self;
    PushHandle(&args, copy);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_GetActivator
int Script_GetActivator(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "CallF_GetActivator");
    Handle copy = context->activator;
    PushHandle(&args, copy);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_GetPrevious
int Script_GetPrevious(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "CallF_GetPrevious");
    Handle copy = context->previous;
    PushHandle(&args, copy);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_GetPlayer
int Script_GetPlayer(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "CallF_GetPlayer");
    Handle copy = world->player;
    PushHandle(&args, copy);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_GetGameTime
int Script_GetGameTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "CallF_GetDeltaTime");
    PushFloat(&args, gameClock->scaledDelta);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_GetElapsedTime
int Script_GetElapsedTime(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "CallF_GetElapsedTime");
    PushFloat(&args, (float)gameClock->scaledElapsed);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_PauseGame
int Script_PauseGame(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_PauseGame");
    bool paused;
    PopBool(&args, paused);
    SetPaused(gameClock, paused);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_GetEntity
int Script_GetEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetEntity");
    Name name = {emptyName};
    PopName(&args, name);
    Handle found = FindEntity(world, name);
    PushHandle(&args, found);
    ReleaseName(&name);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_DestroyEntity
int Script_DestroyEntity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_DestroyEntity");
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    if (handle.id == registry->player.id) return Finish(args, 0);
    Destroy(registry, handle);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_IsCharacter
int Script_IsCharacter(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "CallF_IsCharacter");
    Handle handle;
    PopHandle(&args, handle);
    PushBool(&args, Character(world, handle));
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_GetName
int Script_GetName(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetName");
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) return Finish(args, 0);
    ReturnedName name = reinterpret_cast<NamedEntity*>(entity)->GetName();
    PushString(&args, name.text);
    ReleaseName(&name);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_IsValidHandle
int Script_IsValidHandle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_IsValidHandle");
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    PushBool(&args, entity != 0);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_Exists
int Script_Exists(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_Exists");
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    PushBool(&args, entity != 0);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_IsPlayer
int Script_IsPlayer(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_IsPlayerCharacter");
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    bool result = false;
    if (entity) result = entity == Player();
    PushBool(&args, result);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_IsAlive
int Script_IsAlive(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Script_IsCharacterAlive");
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    bool result = false;
    if (entity) result = Alive(entity, true);
    PushBool(&args, result);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_GetTicketCount
int Script_GetTicketCount(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "Call_GetTicketCount");
    int tickets = 0;
    EntityView* player = Player();
    if (player) {
        PropertyInterface* inventory = GetInventory(player);
        if (inventory) tickets = ReadTickets(inventory);
    }
    PushInt(&args, tickets);
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_ResetTicketCount
int Script_ResetTicketCount(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "Call_ResetTicketCount");
    EntityView* player = Player();
    if (player) {
        PropertyInterface* inventory = GetInventory(player);
        if (inventory) ResetTickets(inventory);
    }
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_GetVelocity
int Script_GetVelocity(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetVelocity");
    EntityView* entity = 0;
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    ScriptVector value;
    if (entity) {
        Velocity(entity, value);
        PushVector(&args, value);
        return Finish(args, 1);
    }
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_GetFacing
int Script_GetFacing(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetFacing");
    EntityView* entity = 0;
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    ScriptVector value;
    if (entity) {
        GetBasisAxis(entity, value, 2);
        PushVector(&args, value);
        return Finish(args, 1);
    }
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_GetUp
int Script_GetUp(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetUp");
    EntityView* entity = 0;
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    ScriptVector value;
    if (entity) {
        GetBasisAxis(entity, value, 1);
        PushVector(&args, value);
        return Finish(args, 1);
    }
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_GetLeft
int Script_GetLeft(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetLeft");
    EntityView* entity = 0;
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    ScriptVector value;
    if (entity) {
        GetBasisAxis(entity, value, 0);
        PushVector(&args, value);
        return Finish(args, 1);
    }
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_GetVisualScale
int Script_GetVisualScale(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "Call_GetVisualScale");
    EntityView* entity;
    PopEntityPointer(&args, entity);
    if (entity) {
        PushFloat(&args, GetEntityScale(entity));
        return Finish(args, 1);
    }
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_SetVisualScale
int Script_SetVisualScale(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 2, "Call_SetVisualScale");
    EntityView* entity;
    float scale;
    PopFloat(&args, scale);
    PopEntityPointer(&args, entity);
    if (entity) SetEntityScale(entity, scale);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_GetWasQuitGame
int Script_GetWasQuitGame(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "GetWasQuitGame");
    PushBool(&args, WasQuit(session));
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_GetWasEndGame
int Script_GetWasEndGame(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "GetWasEndGame");
    PushBool(&args, WasEnd(session));
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_SetEndingGame
int Script_SetEndingGame(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "SetEndingGame");
    bool ending;
    PopBool(&args, ending);
    SetEnding(session, ending);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_BuildConfig
int Script_BuildConfig(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 0, "BuildConfig");
    PushString(&args, "FINAL");
    return Finish(args, 1);
}
#endif

#ifdef RANGE_Script_FireUser1
int Script_FireUser1(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "FireUser1");
    Handle handle;
    PopHandle(&args, handle);
    if (handle.id) Fire(handle, FireUser1);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_FireUser2
int Script_FireUser2(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "FireUser2");
    Handle handle;
    PopHandle(&args, handle);
    if (handle.id) Fire(handle, FireUser2);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_FireUser3
int Script_FireUser3(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "FireUser3");
    Handle handle;
    PopHandle(&args, handle);
    if (handle.id) Fire(handle, FireUser3);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_FireUser4
int Script_FireUser4(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "FireUser4");
    Handle handle;
    PopHandle(&args, handle);
    if (handle.id) Fire(handle, FireUser4);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_AdvanceBossStage
int Script_AdvanceBossStage(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "AdvanceBossStage");
    Handle handle;
    PopHandle(&args, handle);
    if (handle.id) Fire(handle, AdvanceBossStage);
    return Finish(args, 0);
}
#endif

#ifdef RANGE_Script_GetEntityGroupSize
int Script_GetEntityGroupSize(ScriptState* state) {
    ScriptArgs args = {state};
    CheckArguments(args, 1, "GetEntityGroupSize");
    Name group = {emptyName};
    PopName(&args, group);
    GroupIterator it = FindGroup(directory, group);
    int count = 0;
    while (it.current) {
        ++count;
        NextMember(&it);
    }
    PushInt(&args, count);
    ReleaseName(&group);
    return Finish(args, 1);
}
#endif
}
